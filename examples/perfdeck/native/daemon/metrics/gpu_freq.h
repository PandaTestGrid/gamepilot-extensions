#ifndef HAPPY_ANDROID_DAEMON_GPU_FREQ_H
#define HAPPY_ANDROID_DAEMON_GPU_FREQ_H

#include "base_metric_stat.h"

#include <cstdint>

namespace perfdeck {
class Performance;
}

// GPU 频率指标；具体读取 sysfs / HAL 等后续实现。
class GpuFreqStat : public BaseMetricStat {
 public:
  GpuFreqStat();
  ~GpuFreqStat() override;

  void enable() override;
  void disable() override;
  void update(perfdeck::Performance& perf) override;

 private:
  static void check_available();
  static bool read_gpu_freq_mhz(uint32_t& mhz_out);
  bool enabled_ = false;
  uint32_t last_gpu_freq_mhz_ = 0;
};

#endif  // HAPPY_ANDROID_DAEMON_GPU_FREQ_H
