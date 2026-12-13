#include "daemon.h"
#include "app_connection.h"
#include "connection_handler.h"
#include "dex_process.h"
#include "log.h"
#include "screenshot.h"

#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <thread>

namespace {

const uint16_t k_client_port = 9999;
const uint16_t k_app_port = 9998;

int create_tcp_listen_socket(in_addr_t bind_addr, uint16_t port) {
  const int backlog = 4;
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) {
    error_log("socket failed: %s (errno=%d)", strerror(errno), errno);
    return -1;
  }
  int on = 1;
  setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = bind_addr;
  addr.sin_port = htons(port);
  const char *addr_str =
      (bind_addr == htonl(INADDR_ANY)) ? "0.0.0.0" : "127.0.0.1";
  if (bind(fd, reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) < 0) {
    error_log("bind tcp failed (%s:%u): %s (errno=%d)", addr_str,
              static_cast<unsigned>(port), strerror(errno), errno);
    close(fd);
    return -1;
  }
  if (listen(fd, backlog) < 0) {
    error_log("listen tcp failed (%s:%u): %s (errno=%d)", addr_str,
              static_cast<unsigned>(port), strerror(errno), errno);
    close(fd);
    return -1;
  }
  info_log("bind tcp success: %s:%u", addr_str, static_cast<unsigned>(port));
  return fd;
}

} // namespace

int run() {
  signal(SIGPIPE, SIG_IGN);
  info_log("PerfDeckDaemon starting...");

  start_dex_process();

  int client_listen_fd =
      create_tcp_listen_socket(htonl(INADDR_LOOPBACK), k_client_port);
  if (client_listen_fd < 0)
    return 1;

  int app_listen_fd =
      create_tcp_listen_socket(htonl(INADDR_LOOPBACK), k_app_port);
  if (app_listen_fd < 0)
    return 1;

  for (;;) {
    fd_set read_set;
    FD_ZERO(&read_set);
    FD_SET(client_listen_fd, &read_set);
    int nfds = client_listen_fd;
    if (app_listen_fd >= 0) {
      FD_SET(app_listen_fd, &read_set);
      if (app_listen_fd > nfds)
        nfds = app_listen_fd;
    }

    int r = select(nfds + 1, &read_set, nullptr, nullptr, nullptr);
    if (r <= 0)
      continue;

    if (app_listen_fd >= 0 && FD_ISSET(app_listen_fd, &read_set)) {
      struct sockaddr_in peer;
      socklen_t peer_len = sizeof(peer);
      int app_fd = accept(
          app_listen_fd, reinterpret_cast<struct sockaddr *>(&peer), &peer_len);
      if (app_fd >= 0) {
        info_log("app connected: fd=%d", app_fd);
        set_app_fd(app_fd);
      } else {
        error_log("accept app failed: %s (errno=%d)", strerror(errno), errno);
      }
    }

    if (FD_ISSET(client_listen_fd, &read_set)) {
      struct sockaddr_in peer;
      socklen_t peer_len = sizeof(peer);
      int client_fd =
          accept(client_listen_fd, reinterpret_cast<struct sockaddr *>(&peer),
                 &peer_len);
      if (client_fd >= 0) {
        info_log("client connected: fd=%d", client_fd);
        std::thread(handle_client, client_fd).detach();
      } else {
        error_log("accept client failed: %s (errno=%d)", strerror(errno),
                  errno);
      }
    }
  }
  close(client_listen_fd);
  if (app_listen_fd >= 0)
    close(app_listen_fd);
  return 0;
}
