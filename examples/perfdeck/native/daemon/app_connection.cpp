#include "app_connection.h"
#include "daemon.h"
#include "packet_parser.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <unistd.h>
#include <poll.h>
#include <cstring>
#include <mutex>

namespace {

const size_t k_max_message_size = 1024 * 1024;
const int k_default_timeout_ms = 3000;

static int g_app_fd = -1;
static std::mutex g_app_fd_mutex;

static bool read_full(int fd, void* buf, size_t n, int timeout_ms) {
    char* p = static_cast<char*>(buf);
    while (n > 0) {
        struct pollfd pfd = { fd, POLLIN, 0 };
        int r = poll(&pfd, 1, timeout_ms);
        if (r <= 0) return false;
        if (pfd.revents & (POLLHUP | POLLERR)) return false;
        ssize_t nr = read(fd, p, n);
        if (nr <= 0) return false;
        p += static_cast<size_t>(nr);
        n -= static_cast<size_t>(nr);
    }
    return true;
}

static bool write_full(int fd, const void* buf, size_t n) {
    const char* p = static_cast<const char*>(buf);
    while (n > 0) {
        ssize_t w = write(fd, p, n);
        if (w <= 0) return false;
        p += static_cast<size_t>(w);
        n -= static_cast<size_t>(w);
    }
    return true;
}

}  // namespace

void set_app_fd(int fd) {
    std::lock_guard<std::mutex> lock(g_app_fd_mutex);
    if (g_app_fd >= 0) {
        close(g_app_fd);
        g_app_fd = -1;
    }
    g_app_fd = fd;
}

void clear_app_fd() {
    std::lock_guard<std::mutex> lock(g_app_fd_mutex);
    if (g_app_fd >= 0) {
        close(g_app_fd);
        g_app_fd = -1;
    }
}

int get_app_fd() {
    std::lock_guard<std::mutex> lock(g_app_fd_mutex);
    return g_app_fd;
}

bool send_get_power_req_wait_rsp(perfdeck::Power& result, int timeout_ms) {
    if (timeout_ms <= 0) timeout_ms = k_default_timeout_ms;

    int fd;
    {
        std::lock_guard<std::mutex> lock(g_app_fd_mutex);
        fd = g_app_fd;
    }
    if (fd < 0) return false;

    perfdeck::GetPowerReq req;
    std::string body;
    if (!req.SerializeToString(&body)) return false;
    uint32_t len = static_cast<uint32_t>(body.size());
    if (len > k_max_message_size) return false;

    unsigned char header[5];
    header[0] = static_cast<unsigned char>(msg_get_power_req);
    header[1] = (len >> 24) & 0xff;
    header[2] = (len >> 16) & 0xff;
    header[3] = (len >> 8) & 0xff;
    header[4] = len & 0xff;

    if (!write_full(fd, header, sizeof(header))) {
        clear_app_fd();
        return false;
    }
    if (!write_full(fd, body.data(), body.size())) {
        clear_app_fd();
        return false;
    }

    if (!read_full(fd, header, sizeof(header), timeout_ms)) {
        clear_app_fd();
        return false;
    }
    len = (static_cast<uint32_t>(header[1]) << 24) |
          (static_cast<uint32_t>(header[2]) << 16) |
          (static_cast<uint32_t>(header[3]) << 8) |
          static_cast<uint32_t>(header[4]);
    if (len > k_max_message_size) return false;

    std::string rsp_body;
    rsp_body.resize(len);
    if (!read_full(fd, &rsp_body[0], len, timeout_ms)) {
        clear_app_fd();
        return false;
    }

    unsigned char pkt_type = header[0];
    if (pkt_type != static_cast<unsigned char>(msg_get_power_rsp)) return false;

    perfdeck::GetPowerRsp rsp;
    if (!rsp.ParseFromString(rsp_body)) return false;

    result.Clear();
    result.set_volatage(rsp.volatage());
    result.set_current(rsp.current());
    result.set_power(rsp.power());
    return true;
}
