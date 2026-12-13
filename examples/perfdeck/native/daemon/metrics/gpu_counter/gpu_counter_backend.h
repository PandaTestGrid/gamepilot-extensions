#ifndef HAPPY_ANDROID_DAEMON_GPU_COUNTER_BACKEND_H
#define HAPPY_ANDROID_DAEMON_GPU_COUNTER_BACKEND_H

#include <cstdint>

namespace perfdeck {
class GpuCounter;
class GetGpuCounterInfoRsp;
} // namespace perfdeck

class IGpuCounterBackend {
public:
  virtual ~IGpuCounterBackend() = default;
  virtual void enable() = 0;
  virtual void disable() = 0;
  virtual bool update(perfdeck::GpuCounter &result) = 0;
  virtual bool get_group_infos(perfdeck::GetGpuCounterInfoRsp &rsp) = 0;

  virtual void apply_gpu_metric(bool enable, int32_t group_id,
                                int32_t metric_id) = 0;
  virtual void reset_gpu_metrics_to_all_mode() = 0;
  virtual void clear_gpu_registered_metrics_state() = 0;
};

#endif // HAPPY_ANDROID_DAEMON_GPU_COUNTER_BACKEND_H
