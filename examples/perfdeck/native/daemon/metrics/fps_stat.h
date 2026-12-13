#ifndef HAPPY_ANDROID_DAEMON_FPS_STAT_H
#define HAPPY_ANDROID_DAEMON_FPS_STAT_H

#include "base_metric_stat.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace perfdeck {
class Performance;
}

class FpsLatencyCalculator {
public:
  explicit FpsLatencyCalculator(std::string display_layer);

  const std::string &display_layer() const { return display_layer_; }

  uint32_t vsync_period_ns() const { return vsync_period_ns_; }
  void set_vsync_period_ns(uint32_t ns) { vsync_period_ns_ = ns; }

  bool parse_latency_dump(FILE *fp, int64_t sample_ts_ns, int64_t time_delta,
                          perfdeck::Performance &perf);

  void set_pending_extra_frames_from(const perfdeck::FpsStat &src);

private:
  std::string display_layer_;
  int64_t pre_last_vsync_time_ = 0;
  int64_t pre_last_enqueue_time_ = 0;
  int64_t pre_last_gpu_complete_time_ = 0;
  uint32_t vsync_period_ns_ = 0;
  int64_t last_sample_ts_ns_ = 0;
  std::vector<perfdeck::FrameInfo> pending_extra_sample_frames_;
};

// FPS 指标采集：继承 BaseMetricStat，通过 dumpsys SurfaceFlinger --latency
class FpsStat : public BaseMetricStat {
public:
  FpsStat();
  ~FpsStat() override;
  void enable() override;
  void disable() override;
  void update(perfdeck::Performance &perf) override;
  void set_app_package_name(const std::string &package_name);
  void set_time_delta(int64_t time_delta);
  void reset();

private:
  void collect_layers_for_app();
  static std::string shell_single_quote(const std::string &s);
  static void preprocess_layer_name(std::string &line);
  static bool should_skip_layer_name(const std::string &layer);

  int try_single_layer(FpsLatencyCalculator &calc, perfdeck::Performance &perf,
                       int64_t sample_ts_ns);
  int try_layers_vector(
      std::vector<std::shared_ptr<FpsLatencyCalculator>> &layers,
      perfdeck::Performance &perf, int64_t sample_ts_ns);
  void reset_state();
  void bump_high_refresh_cancel_token();
  void schedule_high_refresh_extra_sample(const std::string &layer);
  void high_refresh_extra_sample(const std::string &layer);

  FpsLatencyCalculator *find_calculator(const std::string &display_layer);

  bool skip_to_refresh_period_line(FILE *fp, char *buf, size_t buf_size,
                                   uint32_t *period_out);

  bool enabled_ = false;
  std::string app_package_name_;
  std::vector<std::shared_ptr<FpsLatencyCalculator>> surface_layers_;
  std::vector<std::shared_ptr<FpsLatencyCalculator>> activity_layers_;
  std::string latency_layer_;
  int64_t time_delta_ = 0;

  uint32_t vsync_period_ns_ = 0;

  std::mutex stat_mutex_;
  std::atomic<uint64_t> high_refresh_cancel_token_{0};
};

#endif // HAPPY_ANDROID_DAEMON_FPS_STAT_H
