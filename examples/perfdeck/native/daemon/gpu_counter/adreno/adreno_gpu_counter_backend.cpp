#include "adreno_gpu_counter_backend.h"

#include "../../file_util.h"
#include "../../log.h"
#include "../../protobuf/PerfDeckMessage.pb.h"
#include "kgsl_axx_metric_base.h"
#include "kgsl_util.h"

#include <cmath>
#include <utility>
#include <vector>

AdrenoGpuCounterBackend::AdrenoGpuCounterBackend(std::string vendor_name)
    : vendor_name_(std::move(vendor_name)) {
  auto fp = util_fopen("/sys/class/kgsl/kgsl-3d0/max_gpuclk", "r");
  if (fp) {
    fscanf(fp.get(), "%lf", &gpu_max_frequency_);
    info_log("GPU max frequency: %lf", gpu_max_frequency_);
  } else {
    error_log("Failed to open /sys/class/kgsl/kgsl-3d0/max_gpuclk");
    gpu_max_frequency_ = 0.0;
  }

  device_id_ = device_id(vendor_name_);
  metrics_root_ = AdrenoMetricsFactory::create_by_device_name(
      vendor_name_, gpu_max_frequency_);
}

AdrenoGpuCounterBackend::~AdrenoGpuCounterBackend() = default;

void AdrenoGpuCounterBackend::enable() { enabled_ = true; }

void AdrenoGpuCounterBackend::disable() {
  enabled_ = false;
  group_infos_sent_ = false;
  release_all_registered_metrics();
}

void AdrenoGpuCounterBackend::apply_gpu_metric(bool enable, int32_t group_id,
                                               int32_t metric_id) {
  const auto key = std::make_pair(group_id, metric_id);
  if (enable) {
    if (active_gpu_metrics_.insert(key).second && initialized_) {
      register_one_metric(key);
    }
  } else {
    active_gpu_metrics_.erase(key);
    if (initialized_) {
      unregister_one_metric(key);
    }
  }
}

void AdrenoGpuCounterBackend::reset_gpu_metrics_to_all_mode() {
  active_gpu_metrics_.clear();
  if (!initialized_) {
    return;
  }
  for (const auto &b : metric_bindings_) {
    active_gpu_metrics_.insert(
        std::make_pair(b.group_info_id, b.metric_info_id));
  }
  flush_registration_from_state();
}

void AdrenoGpuCounterBackend::clear_gpu_registered_metrics_state() {
  active_gpu_metrics_.clear();
  if (initialized_) {
    release_all_registered_metrics();
  }
}

bool AdrenoGpuCounterBackend::update(perfdeck::GpuCounter &result) {
  if (!enabled_) {
    result.Clear();
    return false;
  }

  if (!ensure_initialized()) {
    result.Clear();
    return false;
  }

  result.Clear();
  const bool should_send_group_infos = !group_infos_sent_;
  if (should_send_group_infos) {
    append_group_infos(result);
  }

  if (!counter_registry_.sample()) {
    return false;
  }

  append_metric_values(result);
  if (should_send_group_infos) {
    group_infos_sent_ = true;
  }
  return true;
}

bool AdrenoGpuCounterBackend::get_group_infos(
    perfdeck::GetGpuCounterInfoRsp &rsp) {
  rsp.Clear();

  perfdeck::GpuCounter temp;
  append_group_infos(temp);
  for (const auto &group : temp.groupinfos()) {
    rsp.add_groupinfos()->CopyFrom(group);
  }
  return true;
}

bool AdrenoGpuCounterBackend::ensure_initialized() {
  if (initialized_) {
    return true;
  }

  if (!metrics_root_) {
    return false;
  }

  if (!counter_registry_.initialize() ||
      !counter_registry_.register_timebase_counter()) {
    counter_registry_.shutdown();
    metrics_root_.reset();
    return false;
  }

  metric_bindings_.clear();
  int next_group_id = 1;
  int next_metric_id = 1;
  for (const auto &group : metrics_root_->metric_groups()) {
    for (const auto &metric : group.label_metrics()) {
      if (metric == nullptr) {
        continue;
      }
      metric_bindings_.push_back({next_group_id, next_metric_id, metric.get()});
      ++next_metric_id;
    }
    ++next_group_id;
  }

  initialized_ = true;
  flush_registration_from_state();
  return true;
}

void AdrenoGpuCounterBackend::flush_registration_from_state() {
  if (!initialized_) {
    return;
  }
  release_all_registered_metrics();
  for (const auto &k : active_gpu_metrics_) {
    register_one_metric(k);
  }
}

void AdrenoGpuCounterBackend::register_one_metric(
    std::pair<int32_t, int32_t> key) {
  if (gpu_metrics_registered_.count(key) != 0U) {
    return;
  }
  AdrenoMetricBase *m = metric_for_binding(key.first, key.second);
  if (m == nullptr) {
    return;
  }
  counter_registry_.register_metric(*m);
  gpu_metrics_registered_.insert(key);
}

void AdrenoGpuCounterBackend::unregister_one_metric(
    std::pair<int32_t, int32_t> key) {
  if (gpu_metrics_registered_.count(key) == 0U) {
    return;
  }
  AdrenoMetricBase *m = metric_for_binding(key.first, key.second);
  if (m != nullptr) {
    counter_registry_.unregister_metric(*m);
  }
  gpu_metrics_registered_.erase(key);
}

void AdrenoGpuCounterBackend::release_all_registered_metrics() {
  if (!initialized_) {
    return;
  }
  for (const auto &k : gpu_metrics_registered_) {
    AdrenoMetricBase *m = metric_for_binding(k.first, k.second);
    if (m != nullptr) {
      counter_registry_.unregister_metric(*m);
    }
  }
  gpu_metrics_registered_.clear();
}

void AdrenoGpuCounterBackend::append_group_infos(
    perfdeck::GpuCounter &result) const {
  int next_group_id = 1;
  int next_metric_id = 1;
  for (const auto &group : metrics_root_->metric_groups()) {
    auto *group_info = result.add_groupinfos();
    group_info->set_id(next_group_id);
    group_info->set_name(group.label_name());
    group_info->set_description(group.label_description());

    for (const auto &metric : group.label_metrics()) {
      if (metric == nullptr) {
        continue;
      }
      auto *metric_info = group_info->add_metricinfos();
      metric_info->set_id(next_metric_id);
      metric_info->set_name(metric->name());
      metric_info->set_description(metric->description());
      metric_info->set_unit(metric->unit());
      ++next_metric_id;
    }
    ++next_group_id;
  }
}

void AdrenoGpuCounterBackend::append_metric_values(
    perfdeck::GpuCounter &result) {
  const double timespan = counter_registry_.last_timespan_seconds();
  for (const auto &binding : metric_bindings_) {
    if (binding.metric == nullptr) {
      continue;
    }
    const auto key =
        std::make_pair(binding.group_info_id, binding.metric_info_id);
    if (!gpu_metrics_registered_.count(key)) {
      continue;
    }

    double value = 0.0;
    if (!binding.metric->get_computed_value(value, timespan) ||
        !std::isfinite(value)) {
      continue;
    }

    auto *metric = result.add_metrics();
    metric->set_groupid(binding.group_info_id);
    metric->set_metricid(binding.metric_info_id);
    metric->set_value(value);
  }
}

AdrenoMetricBase *
AdrenoGpuCounterBackend::metric_for_binding(int32_t group_id,
                                            int32_t metric_id) const {
  for (const auto &b : metric_bindings_) {
    if (b.group_info_id == group_id && b.metric_info_id == metric_id) {
      return b.metric;
    }
  }
  return nullptr;
}
