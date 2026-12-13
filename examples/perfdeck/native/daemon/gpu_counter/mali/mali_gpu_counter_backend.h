#ifndef HAPPY_ANDROID_DAEMON_MALI_GPU_COUNTER_BACKEND_H
#define HAPPY_ANDROID_DAEMON_MALI_GPU_COUNTER_BACKEND_H

#include "../gpu_counter_backend.h"

#include <cstdint>
#include <memory>
#include <set>
#include <string>
#include <utility>

namespace perfdeck {
class GpuCounter;
}

class MaliGpuCounterBackend : public IGpuCounterBackend {
public:
  explicit MaliGpuCounterBackend(std::string vendor_name);
  ~MaliGpuCounterBackend() override;

  void enable() override;
  void disable() override;
  bool update(perfdeck::GpuCounter &result) override;
  bool get_group_infos(perfdeck::GetGpuCounterInfoRsp &rsp) override;
  void apply_gpu_metric(bool enable, int32_t group_id,
                        int32_t metric_id) override;
  void reset_gpu_metrics_to_all_mode() override;
  void clear_gpu_registered_metrics_state() override;

private:
  struct Impl;
  std::unique_ptr<Impl> impl_;

  bool enabled_ = true;
  std::string vendor_name_;
  bool group_infos_sent_ = false;
  std::set<std::pair<int32_t, int32_t>> active_gpu_metrics_;

  bool ensure_initialized();
  void append_group_infos(perfdeck::GpuCounter &result) const;
  void append_metric_values(perfdeck::GpuCounter &result,
                            double timespan_seconds) const;
};

#endif // HAPPY_ANDROID_DAEMON_MALI_GPU_COUNTER_BACKEND_H
