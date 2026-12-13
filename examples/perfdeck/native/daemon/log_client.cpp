#include "log_client.h"

#include "client_writer.h"
#include "daemon.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <cstdio>
#include <mutex>

namespace {

constexpr size_t k_max_log_body = 1024 * 1024;

std::mutex g_reg_mutex;
ClientWriter *g_writer = nullptr;

} // namespace

void perfdeck_set_log_client(ClientWriter *writer) {
  std::lock_guard<std::mutex> lock(g_reg_mutex);
  g_writer = writer;
}

void perfdeck_clear_log_client() {
  std::lock_guard<std::mutex> lock(g_reg_mutex);
  g_writer = nullptr;
}

void perfdeck_forward_log(int android_log_level, const char *text) {
  if (text == nullptr || *text == '\0') {
    return;
  }

  ClientWriter *writer = nullptr;
  {
    std::lock_guard<std::mutex> lock(g_reg_mutex);
    writer = g_writer;
  }
  if (writer == nullptr) {
    return;
  }

  perfdeck::DaemonLogNtf msg;
  msg.set_level(android_log_level);
  msg.set_text(text);
  if (msg.text().size() > k_max_log_body) {
    return;
  }
  (void)writer->post(msg_daemon_log_ntf, msg, ClientWriter::DropPolicy::IfBusy);
}

void perfdeck_forward_logf(int android_log_level, const char *fmt, ...) {
  char buf[2048];
  va_list ap;
  va_start(ap, fmt);
  std::vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  buf[sizeof(buf) - 1] = '\0';
  perfdeck_forward_log(android_log_level, buf);
}
