#include "connection_handler.h"
#include "client_writer.h"
#include "constants.h"
#include "daemon.h"
#include "data_collector.h"
#include "log.h"
#include "packet_parser.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <unistd.h>

#include <atomic>
#include <chrono>
#include <string>
#include <thread>

namespace {

const size_t k_read_buf_size = 4096;
constexpr int k_default_power_interval_ms = 200;
constexpr int k_min_power_interval_ms = 100;
constexpr int k_max_power_interval_ms = 10000;

int clamp_power_interval_ms(int interval_ms) {
  if (interval_ms < k_min_power_interval_ms) {
    return k_min_power_interval_ms;
  }
  if (interval_ms > k_max_power_interval_ms) {
    return k_max_power_interval_ms;
  }
  return interval_ms;
}

static void
on_dispatch_message(int client_fd, unsigned char type, const std::string &body,
                    ClientWriter &writer, std::atomic<bool> &collect_running,
                    DataCollector &collector, std::thread &collector_thread,
                    std::thread &gpu_collector_thread,
                    std::thread &power_collector_thread,
                    std::atomic<int> &power_interval_ms, bool &should_close) {
  debug_log("dispatch message: fd=%d type=%u body_len=%u", client_fd,
            static_cast<unsigned>(type), static_cast<unsigned>(body.size()));
  switch (static_cast<message_type>(type)) {
  case msg_version_check_req: {
    perfdeck::VersionCheckReq req;
    if (!req.ParseFromString(body)) {
      error_log("parse VersionCheckReq failed: fd=%d body_len=%u", client_fd,
                static_cast<unsigned>(body.size()));
      return;
    }
    perfdeck::VersionCheckRsp rsp;
    rsp.mutable_version()->set_version(perfdeck::kDaemonVersion);
    writer.post(msg_version_check_rsp, rsp, ClientWriter::DropPolicy::Never);
    info_log("version check rsp sent: fd=%d daemon_version=%s", client_fd,
             perfdeck::kDaemonVersion);
    break;
  }
  case msg_get_gpu_counter_info_req: {
    perfdeck::GetGpuCounterInfoReq req;
    if (!req.ParseFromString(body)) {
      error_log("parse GetGpuCounterInfoReq failed: fd=%d body_len=%u",
                client_fd, static_cast<unsigned>(body.size()));
      return;
    }
    perfdeck::GetGpuCounterInfoRsp rsp;
    collector.get_gpu_counter_info(rsp);
    writer.post(msg_get_gpu_counter_info_rsp, rsp,
                ClientWriter::DropPolicy::Never);
    info_log("gpu counter info rsp sent: fd=%d groups=%u", client_fd,
             static_cast<unsigned>(rsp.groupinfos_size()));
    break;
  }
  case msg_enable_metric_req: {
    perfdeck::EnableMetric req;
    if (!req.ParseFromString(body)) {
      error_log("parse EnableMetric failed: fd=%d body_len=%u", client_fd,
                static_cast<unsigned>(body.size()));
      return;
    }
    collector.apply_enable_metric(req.enable(), req.metrictype());
    break;
  }
  case msg_enable_gpu_metric_req: {
    perfdeck::EnableGpuMetric req;
    if (!req.ParseFromString(body)) {
      error_log("parse EnableGpuMetric failed: fd=%d body_len=%u", client_fd,
                static_cast<unsigned>(body.size()));
      return;
    }
    collector.apply_enable_gpu_metric(req.enable(), req.groupid(),
                                      req.metricid());
    break;
  }
  case msg_set_screenshot_interval_req: {
    perfdeck::SetScreenshotInterval req;
    if (!req.ParseFromString(body)) {
      error_log("parse SetScreenshotInterval failed: fd=%d body_len=%u",
                client_fd, static_cast<unsigned>(body.size()));
      return;
    }
    collector.set_screenshot_interval(req.interval());
    break;
  }
  case msg_set_power_interval_req: {
    // SetPowerInterval.intervalMs 与 SetScreenshotInterval.interval 都是 field 1 的 int32。
    perfdeck::SetScreenshotInterval req;
    if (!req.ParseFromString(body)) {
      error_log("parse SetPowerInterval failed: fd=%d body_len=%u", client_fd,
                static_cast<unsigned>(body.size()));
      return;
    }
    const int interval_ms = clamp_power_interval_ms(req.interval());
    power_interval_ms.store(interval_ms);
    info_log("power sample interval set: fd=%d interval_ms=%d", client_fd,
             interval_ms);
    break;
  }
  case msg_start_test_req: {
    perfdeck::StartTestReq req;
    if (!req.ParseFromString(body)) {
      error_log("parse StartTestReq failed: fd=%d body_len=%u", client_fd,
                static_cast<unsigned>(body.size()));
      return;
    }
    if (req.has_appinfo() && !req.appinfo().packagename().empty()) {
      collector.set_app_package_name(req.appinfo().packagename());
    }
    if (collect_running) {
      perfdeck::StartTestRsp rsp;
      writer.post(msg_start_test_rsp, rsp, ClientWriter::DropPolicy::Never);
      info_log("start test ignored (already running): fd=%d", client_fd);
      break;
    }
    collector.on_start_test();
    collect_running = true;
    collector_thread = std::thread([&writer, &collector, &collect_running]() {
      while (collect_running) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
        if (!collect_running) {
          break;
        }
        collector.collect_and_dispatch_async_without_gpu(
            [&writer](const perfdeck::Performance &perf) {
              writer.post(msg_performance, perf,
                          ClientWriter::DropPolicy::KeepSample);
            });
      }
    });
    gpu_collector_thread =
        std::thread([&writer, &collector, &collect_running]() {
          while (collect_running) {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            if (!collect_running) {
              break;
            }
            collector.collect_and_dispatch_metric_async(
                perfdeck::GPU_COUNTER,
                [&writer](const perfdeck::Performance &perf) {
                  writer.post(msg_performance, perf,
                              ClientWriter::DropPolicy::GpuSample);
                });
          }
        });
    power_collector_thread =
        std::thread([&writer, &collector, &collect_running, &power_interval_ms]() {
          while (collect_running) {
            const int interval_ms = power_interval_ms.load();
            std::this_thread::sleep_for(std::chrono::milliseconds(interval_ms));
            if (!collect_running) {
              break;
            }
            collector.collect_and_dispatch_metric_async(
                perfdeck::POWER,
                [&writer](const perfdeck::Performance &perf) {
                  writer.post(msg_performance, perf,
                              ClientWriter::DropPolicy::KeepSample);
                });
          }
        });
    {
      perfdeck::StartTestRsp rsp;
      writer.post(msg_start_test_rsp, rsp, ClientWriter::DropPolicy::Never);
    }
    info_log("start test ack sent: fd=%d", client_fd);
    break;
  }
  case msg_stop_test_req: {
    perfdeck::StopTestReq req;
    if (!req.ParseFromString(body)) {
      error_log("parse StopTestReq failed: fd=%d body_len=%u", client_fd,
                static_cast<unsigned>(body.size()));
      return;
    }
    collect_running = false;
    if (collector_thread.joinable()) {
      collector_thread.join();
    }
    if (gpu_collector_thread.joinable()) {
      gpu_collector_thread.join();
    }
    if (power_collector_thread.joinable()) {
      power_collector_thread.join();
    }
    collector.on_stop_test();
    {
      perfdeck::StopTestRsp rsp;
      writer.post(msg_stop_test_rsp, rsp, ClientWriter::DropPolicy::Never);
    }
    info_log("stop test ack sent, closing connection: fd=%d", client_fd);
    break;
  }
  default:
    debug_log("ignore unknown message type: fd=%d type=%u", client_fd,
              static_cast<unsigned>(type));
    break;
  }
}

} // namespace

void handle_client(int client_fd) {
  ClientWriter writer(client_fd);
  perfdeck_set_log_client(&writer);
  info_log("handle_client start: fd=%d", client_fd);
  packet_parser parser;
  char read_buf[k_read_buf_size];
  bool should_close = false;
  std::atomic<bool> collect_running{false};
  std::atomic<int> power_interval_ms{k_default_power_interval_ms};
  DataCollector collector;
  std::thread collector_thread;
  std::thread gpu_collector_thread;
  std::thread power_collector_thread;

  while (!should_close) {
    ssize_t nread = read(client_fd, read_buf, sizeof(read_buf));
    if (nread <= 0) {
      info_log("client read closed/error: fd=%d nread=%d", client_fd,
               static_cast<int>(nread));
      break;
    }
    debug_log("client read bytes: fd=%d nread=%d", client_fd,
              static_cast<int>(nread));
    parser.add_data(read_buf, static_cast<size_t>(nread));

    for (;;) {
      unsigned char pkt_type;
      std::string pkt_body;
      int res = parser.get_packet(pkt_type, pkt_body);
      if (res == 1) {
        on_dispatch_message(client_fd, pkt_type, pkt_body, writer,
                            collect_running, collector, collector_thread,
                            gpu_collector_thread, power_collector_thread,
                            power_interval_ms, should_close);
        if (should_close)
          break;
      } else if (res == -1) {
        error_log("packet parse failed: fd=%d", client_fd);
        should_close = true;
        break;
      } else {
        break;
      }
    }
  }
  collect_running = false;
  if (collector_thread.joinable()) {
    collector_thread.join();
  }
  if (gpu_collector_thread.joinable()) {
    gpu_collector_thread.join();
  }
  if (power_collector_thread.joinable()) {
    power_collector_thread.join();
  }
  perfdeck_clear_log_client();
  writer.shutdown_fd();
  writer.stop();
  close(client_fd);
  info_log("handle_client end: fd=%d", client_fd);
}
