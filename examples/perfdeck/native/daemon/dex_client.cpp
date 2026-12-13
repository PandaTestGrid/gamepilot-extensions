#include "dex_client.h"

#include "log.h"

#include <cerrno>
#include <cstring>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

std::string DexClient::query(const std::string& request) {
  int fd = socket(AF_UNIX, SOCK_STREAM, 0);
  if (fd < 0) {
    error_log("dex_client: socket() failed errno=%d (%s)", errno,
              strerror(errno));
    return {};
  }

  struct sockaddr_un addr {};
  addr.sun_family = AF_UNIX;
  const size_t name_len = strlen(kDexSockName);
  addr.sun_path[0] = '\0';
  memcpy(addr.sun_path + 1, kDexSockName, name_len);
  const socklen_t addr_len = static_cast<socklen_t>(
      offsetof(struct sockaddr_un, sun_path) + 1 + name_len);

  if (connect(fd, reinterpret_cast<struct sockaddr*>(&addr), addr_len) < 0) {
    error_log("dex_client: connect failed errno=%d (%s) path='%s' addr_len=%u",
              errno, strerror(errno), kDexSockName,
              static_cast<unsigned>(addr_len));
    close(fd);
    return {};
  }

  std::string req = request + "\n";
  if (write(fd, req.c_str(), req.size()) < 0) {
    error_log("dex_client: write failed errno=%d (%s)", errno,
              strerror(errno));
    close(fd);
    return {};
  }

  char buf[256]{};
  int n = static_cast<int>(read(fd, buf, sizeof(buf) - 1));
  close(fd);

  if (n < 0) {
    error_log("dex_client: read failed errno=%d (%s)", errno, strerror(errno));
    return {};
  }
  if (n == 0) {
    debug_log("dex_client: server closed without response");
    return {};
  }

  std::string resp(buf, static_cast<size_t>(n));
  while (!resp.empty() && (resp.back() == '\n' || resp.back() == '\r')) {
    resp.pop_back();
  }
  return resp;
}
