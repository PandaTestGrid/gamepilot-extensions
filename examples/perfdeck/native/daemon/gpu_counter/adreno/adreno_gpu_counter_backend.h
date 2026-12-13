#ifndef HAPPY_ANDROID_DAEMON_ADRENO_GPU_COUNTER_BACKEND_H
#define HAPPY_ANDROID_DAEMON_ADRENO_GPU_COUNTER_BACKEND_H

#include "../gpu_counter_backend.h"
#include "adreno_counter_registry.h"
#include "kgsl_metrics.h"

#include <cstdint>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

class AdrenoMetricBase;

class AdrenoGpuCounterBackend : public IGpuCounterBackend {
public:
  explicit AdrenoGpuCounterBackend(std::string vendor_name);
  ~AdrenoGpuCounterBackend() override;
  void enable() override;
  void disable() override;
  bool update(perfdeck::GpuCounter &result) override;
  bool get_group_infos(perfdeck::GetGpuCounterInfoRsp &rsp) override;
  void apply_gpu_metric(bool enable, int32_t group_id,
                        int32_t metric_id) override;
  void reset_gpu_metrics_to_all_mode() override;
  void clear_gpu_registered_metrics_state() override;

private:
  struct MetricBinding {
    int group_info_id = 0;
    int metric_info_id = 0;
    AdrenoMetricBase *metric = nullptr;
  };

  bool ensure_initialized();
  void append_group_infos(perfdeck::GpuCounter &result) const;
  void append_metric_values(perfdeck::GpuCounter &result);
  void flush_registration_from_state();
  void register_one_metric(std::pair<int32_t, int32_t> key);
  void unregister_one_metric(std::pair<int32_t, int32_t> key);
  void release_all_registered_metrics();
  AdrenoMetricBase *metric_for_binding(int32_t group_id,
                                       int32_t metric_id) const;

  bool enabled_ = true;
  std::string vendor_name_;
  int device_id_ = 0;
  double gpu_max_frequency_ = 0.0;
  bool initialized_ = false;
  bool group_infos_sent_ = false;
  std::unique_ptr<AxxBase> metrics_root_;
  AdrenoCounterRegistry counter_registry_;
  std::vector<MetricBinding> metric_bindings_;
  std::set<std::pair<int32_t, int32_t>> active_gpu_metrics_;
  std::set<std::pair<int32_t, int32_t>> gpu_metrics_registered_;
};

#endif // HAPPY_ANDROID_DAEMON_ADRENO_GPU_COUNTER_BACKEND_H
