#ifndef HAPPY_ANDROID_DAEMON_DATA_COLLECTOR_H
#define HAPPY_ANDROID_DAEMON_DATA_COLLECTOR_H

#include "metrics/base_metric_stat.h"
#include "metrics/fps_stat.h"
#include "metrics/frame_power.h"
#include "metrics/gpu_counter/gpu_counter_stat.h"
#include "metrics/gpu_freq.h"
#include "metrics/gpu_utilization.h"
#include "metrics/cpu_stat.h"
#include "metrics/memory_stat.h"
#include "metrics/power_stat.h"
#include "protobuf/PerfDeckMessage.pb.h"
#include "metrics/screenshot.h"
#include "metrics/temperature.h"

#include <condition_variable>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <utility>

// 按开启的指标驱动各 Stat 采集，并填入 Performance
class DataCollector {
public:
  DataCollector();
  ~DataCollector();

  DataCollector(const DataCollector &) = delete;
  DataCollector &operator=(const DataCollector &) = delete;

  void apply_enable_metric(bool enable, perfdeck::MetricType metric_type);
  void apply_enable_gpu_metric(bool enable, int32_t group_id,
                               int32_t metric_id);
  void on_start_test();
  void on_stop_test();
  // 按当前已开启指标分别异步采集；共用同一 tick 时间戳；每类仅一条
  // Performance。 send_performance 只应入队，勿在回调里阻塞写 socket
  // 或做重采集。每种指标有固定专用线程；若该线程仍在处理上一拍则跳过本拍。
  void collect_and_dispatch_async(
      std::function<void(const perfdeck::Performance &)> send_performance);
  void collect_and_dispatch_async_without_gpu(
      std::function<void(const perfdeck::Performance &)> send_performance);
  void collect_and_dispatch_metric_async(
      perfdeck::MetricType metric_type,
      std::function<void(const perfdeck::Performance &)> send_performance);
  bool get_gpu_counter_info(perfdeck::GetGpuCounterInfoRsp &rsp);
  static int64_t unix_timestamp_ns();
  void set_screenshot_interval(int32_t interval);
  void set_app_package_name(const std::string &package_name);

private:
  struct MetricWorker {
    std::mutex mu;
    std::condition_variable cv;
    bool stop = false;
    bool has_job = false;
    int64_t tick_ts = 0;
    std::function<void(const perfdeck::Performance &)> send_performance;
    std::thread thread;
  };

  bool is_metric_enabled(perfdeck::MetricType metric_type) const;
  void sync_gpu_counter_state();
  void sync_screenshot_state();
  void collect_metric(perfdeck::MetricType metric_type,
                      int64_t timestamp_unix_ns, perfdeck::Performance &perf);
  // 在原始指标采集完成后，按需下发由多路数据合成的 Performance（如 frame
  // power）。
  void dispatch_derived_metrics_if_needed(
      perfdeck::MetricType metric_type, const perfdeck::Performance &perf,
      const std::function<void(const perfdeck::Performance &)>
          &send_performance);
  void collect_and_dispatch_impl(
      const int64_t tick_ts, perfdeck::MetricType metric_type,
      const std::function<void(const perfdeck::Performance &)>
          &send_performance);
  MetricWorker *worker_for(perfdeck::MetricType metric_type);
  void worker_loop(perfdeck::MetricType metric_type, MetricWorker *worker);
  void start_workers();
  void stop_workers();

  std::string app_package_name_;
  std::set<perfdeck::MetricType> enabled_types_;
  std::set<std::pair<int32_t, int32_t>> enabled_gpu_metrics_;
  int32_t screenshot_interval_ = 1;
  std::unique_ptr<PowerStat> power_stat_;
  std::unique_ptr<GpuCounterStat> gpu_counter_stat_;
  std::unique_ptr<GpuFreqStat> gpu_freq_stat_;
  std::unique_ptr<GpuUtilizationStat> gpu_utilization_stat_;
  std::unique_ptr<MemoryStat> memory_stat_;
  std::unique_ptr<CpuStat> cpu_stat_;
  std::unique_ptr<TemperatureStat> temperature_stat_;
  std::unique_ptr<Screenshot> screenshot_stat_;
  std::unique_ptr<FpsStat> fps_stat_;
  std::unique_ptr<FramePowerStat> frame_power_stat_;

  MetricWorker worker_power_;
  MetricWorker worker_gpu_;
  MetricWorker worker_screenshot_;
  MetricWorker worker_fps_;
  MetricWorker worker_gpu_freq_;
  MetricWorker worker_temperature_;
  MetricWorker worker_gpu_utilization_;
  MetricWorker worker_memory_;
  MetricWorker worker_cpu_usage_;
};

#endif // HAPPY_ANDROID_DAEMON_DATA_COLLECTOR_H
