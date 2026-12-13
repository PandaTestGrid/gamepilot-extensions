#ifndef HAPPY_ANDROID_DAEMON_FRAME_POWER_H
#define HAPPY_ANDROID_DAEMON_FRAME_POWER_H

#include "base_metric_stat.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <cstdint>
#include <functional>
#include <mutex>

// 派生指标：第三包仅含 timestamp + framePower（power / 帧数）。
class FramePowerStat : public BaseMetricStat {
public:
  using DispatchFn = std::function<void(const perfdeck::Performance &)>;

  FramePowerStat();
  ~FramePowerStat() override;

  void enable() override;
  void disable() override;
  void update(perfdeck::Performance &perf) override;

  void reset();

  void on_fps_sample(const perfdeck::Performance &fps_perf,
                     DispatchFn send_performance);
  void on_power_sample(const perfdeck::Performance &power_perf,
                       DispatchFn send_performance);

private:
  struct FpsLeg {
    int64_t ts = 0;
    int frames = 0;
  };
  struct PowerLeg {
    int64_t ts = 0;
    double w = 0.0;
  };

  static void fill_frame_power_out(const FpsLeg &f, const PowerLeg &p,
                                   perfdeck::Performance *out);

  std::mutex mutex_;
  FpsLeg last_fps_{};
  PowerLeg last_power_{};
  bool has_last_fps_ = false;
  bool has_last_power_ = false;
  bool enabled_ = false;
};

#endif // HAPPY_ANDROID_DAEMON_FRAME_POWER_H
