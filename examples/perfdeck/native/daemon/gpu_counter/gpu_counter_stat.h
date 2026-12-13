#ifndef HAPPY_ANDROID_DAEMON_GPU_COUNTER_STAT_H
#define HAPPY_ANDROID_DAEMON_GPU_COUNTER_STAT_H

#include "../base_metric_stat.h"
#include <cstdint>
#include <memory>
#include <set>
#include <string>
#include <utility>

namespace perfdeck {
class GpuCounter;
class Performance;
class GetGpuCounterInfoRsp;
} // namespace perfdeck

class IGpuCounterBackend;

enum class GpuVendor {
  unknown = 0,
  adreno,
  mali,
};

class GpuCounterStat : public BaseMetricStat {
public:
  GpuCounterStat();
  ~GpuCounterStat() override;

  // BaseMetricStat 接口
  void enable() override;
  void disable() override;
  void update(perfdeck::Performance &perf) override;

  // 返回 0 表示已更新 result
  int update(perfdeck::GpuCounter &result);
  bool get_group_infos(perfdeck::GetGpuCounterInfoRsp &rsp);
  void apply_gpu_metric(bool enable, int32_t group_id, int32_t metric_id);
  void reset();

private:
  void check_available();
  void detect_gpu_info();

  GpuVendor vendor_ = GpuVendor::unknown;
  std::string vendor_name_;
  std::unique_ptr<IGpuCounterBackend> backend_;
  bool had_check_ = false;
  bool enabled_ = true;
  std::set<std::pair<int32_t, int32_t>> selected_metrics_;
};

#endif // HAPPY_ANDROID_DAEMON_GPU_COUNTER_STAT_H
