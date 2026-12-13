#ifndef HAPPY_ANDROID_DAEMON_SCREENSHOT_H
#define HAPPY_ANDROID_DAEMON_SCREENSHOT_H

#include "base_metric_stat.h"

#include <cstdint>

namespace perfdeck {
class Performance;
}

// 截图指标采集：继承 BaseMetricStat，与 PowerStat / GpuCounterStat 并列
class Screenshot : public BaseMetricStat {
public:
  Screenshot();
  ~Screenshot() override;
  void enable() override;
  void disable() override;
  void update(perfdeck::Performance &perf) override;
  void reset();
  void set_capture_interval(uint32_t interval);

private:
  bool enabled_ = false;
  uint32_t capture_delta_ = 0;
  uint32_t capture_interval_ = 1;
};

#endif // HAPPY_ANDROID_DAEMON_SCREENSHOT_H
