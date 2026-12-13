#ifndef HAPPY_ANDROID_DAEMON_GPU_UTILIZATION_H
#define HAPPY_ANDROID_DAEMON_GPU_UTILIZATION_H

#include "base_metric_stat.h"

#include <mutex>

class GpuUtilizationStat : public BaseMetricStat {
 public:
  GpuUtilizationStat() = default;
  ~GpuUtilizationStat() override = default;

  void enable() override;
  void disable() override;
  void update(perfdeck::Performance& perf) override;

 private:
  void detect_backend_locked();
  bool read_gpu_load(float& load_out);

  bool enabled_ = false;
  bool detected_ = false;
  int backend_index_ = -1;
  std::mutex mutex_;
};

#endif  // HAPPY_ANDROID_DAEMON_GPU_UTILIZATION_H
