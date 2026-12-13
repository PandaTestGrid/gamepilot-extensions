#include "mali_gpu_counter_backend.h"

#include "../../log.h"
#include "../../protobuf/PerfDeckMessage.pb.h"
#include "mali_g1_metrics.h"
#include "mali_g310_metrics.h"
#include "mali_g31_metrics.h"
#include "mali_g510_metrics.h"
#include "mali_g51_metrics.h"
#include "mali_g52_metrics.h"
#include "mali_g57_metrics.h"
#include "mali_g610_metrics.h"
#include "mali_g615_metrics.h"
#include "mali_g620_metrics.h"
#include "mali_g625_metrics.h"
#include "mali_g68_metrics.h"
#include "mali_g710_metrics.h"
#include "mali_g715_metrics.h"
#include "mali_g71_metrics.h"
#include "mali_g720_metrics.h"
#include "mali_g725_metrics.h"
#include "mali_g72_metrics.h"
#include "mali_g76_metrics.h"
#include "mali_g77_metrics.h"
#include "mali_g78_metrics.h"
#include "mali_metric_base.h"

#include <hwcpipe/counter_database.hpp>
#include <hwcpipe/gpu.hpp>
#include <hwcpipe/hwcpipe_counter.h>
#include <hwcpipe/sampler.hpp>

#include <chrono>
#include <cmath>
#include <string>
#include <utility>
#include <vector>

namespace {

std::unique_ptr<GxxBase> create_metrics_root(hwcpipe::device::product_id pid) {
  using hwcpipe::device::product_id;
  switch (pid) {
  case product_id::g31:
    return std::make_unique<G31Metrics>();
  case product_id::g51:
    return std::make_unique<G51Metrics>();
  case product_id::g52:
    return std::make_unique<G52Metrics>();
  case product_id::g57:
  case product_id::g57_2:
    return std::make_unique<G57Metrics>();
  case product_id::g68:
    return std::make_unique<G68Metrics>();
  case product_id::g71:
    return std::make_unique<G71Metrics>();
  case product_id::g72:
    return std::make_unique<G72Metrics>();
  case product_id::g76:
    return std::make_unique<G76Metrics>();
  case product_id::g77:
    return std::make_unique<G77Metrics>();
  case product_id::g78:
  case product_id::g78ae:
    return std::make_unique<G78Metrics>();
  case product_id::g310:
    return std::make_unique<G310Metrics>();
  case product_id::g510:
    return std::make_unique<G510Metrics>();
  case product_id::g610:
    return std::make_unique<G610Metrics>();
  case product_id::g615:
    return std::make_unique<G615Metrics>();
  case product_id::g620:
    return std::make_unique<G620Metrics>();
  case product_id::g625:
    return std::make_unique<G625Metrics>();
  case product_id::g710:
    return std::make_unique<G710Metrics>();
  case product_id::g715:
    return std::make_unique<G715Metrics>();
  case product_id::g720:
    return std::make_unique<G720Metrics>();
  case product_id::g725:
    return std::make_unique<G725Metrics>();
  case product_id::g1_ultra:
  case product_id::g1_premium:
  case product_id::g1_pro:
    return std::make_unique<G1Metrics>();
  default:
    return std::make_unique<G31Metrics>();
  }
}

} // namespace

struct MaliGpuCounterBackend::Impl {
  hwcpipe::gpu gpu{0};
  std::unique_ptr<hwcpipe::sampler<>> sampler;
  std::unique_ptr<MaliHwcpipeReader> reader;
  std::unique_ptr<GxxBase> metrics_root;

  struct MetricBinding {
    int group_info_id = 0;
    int metric_info_id = 0;
    MaliMetricBase *metric = nullptr;
  };
  std::vector<MetricBinding> metric_bindings;
  std::chrono::steady_clock::time_point last_sample_time{};
  bool has_last_sample_time = false;

  ~Impl() {
    if (sampler) {
      std::error_code ec = sampler->stop_sampling();
      if (ec) {
        error_log("Mali sampler stop_sampling: %s", ec.message().c_str());
      }
    }
  }
};

MaliGpuCounterBackend::MaliGpuCounterBackend(std::string vendor_name)
    : vendor_name_(std::move(vendor_name)) {
  impl_ = std::make_unique<Impl>();
  if (!impl_->gpu) {
    error_log("Mali: hwcpipe::gpu(0) invalid (no /dev/mali0 or driver?)");
  }
  const auto product_id = impl_->gpu.get_product_id();
  impl_->metrics_root = create_metrics_root(product_id);
  if (!impl_->metrics_root) {
    error_log("Mali: unsupported product_id for vendor=%s",
              vendor_name_.c_str());
  }
}

MaliGpuCounterBackend::~MaliGpuCounterBackend() = default;

void MaliGpuCounterBackend::enable() {
  enabled_ = true;
  if (impl_ && impl_->sampler) {
    std::error_code ec = impl_->sampler->start_sampling();
    if (ec) {
      error_log("Mali sampler start_sampling after enable: %s",
                ec.message().c_str());
    }
  }
}

void MaliGpuCounterBackend::disable() {
  enabled_ = false;
  group_infos_sent_ = false;
  if (impl_ && impl_->sampler) {
    std::error_code ec = impl_->sampler->stop_sampling();
    if (ec) {
      error_log("Mali sampler stop_sampling on disable: %s",
                ec.message().c_str());
    }
  }
}

void MaliGpuCounterBackend::apply_gpu_metric(bool enable, int32_t group_id,
                                             int32_t metric_id) {
  const auto key = std::make_pair(group_id, metric_id);
  if (enable) {
    active_gpu_metrics_.insert(key);
  } else {
    active_gpu_metrics_.erase(key);
  }
}

void MaliGpuCounterBackend::reset_gpu_metrics_to_all_mode() {
  active_gpu_metrics_.clear();
  if (!ensure_initialized()) {
    return;
  }
  if (active_gpu_metrics_.empty()) {
    for (const auto &b : impl_->metric_bindings) {
      active_gpu_metrics_.insert(
          std::make_pair(b.group_info_id, b.metric_info_id));
    }
  }
}

void MaliGpuCounterBackend::clear_gpu_registered_metrics_state() {
  active_gpu_metrics_.clear();
}

bool MaliGpuCounterBackend::ensure_initialized() {
  if (impl_ && impl_->sampler) {
    return true;
  }

  hwcpipe::sampler_config cfg(impl_->gpu);
  hwcpipe::counter_database db;
  hwcpipe::counter_metadata meta{};

  std::size_t added = 0;
  for (hwcpipe_counter c : db.counters_for_gpu(impl_->gpu)) {
    std::error_code ec = cfg.add_counter(c);
    if (ec) {
      continue;
    }
    ec = db.describe_counter(c, meta);
    if (ec) {
      info_log(
          "Mali: add counter #%zu enum=%d name=<unknown> describe_error=%s",
          added + 1, static_cast<int>(c), ec.message().c_str());
    } else if (meta.name && meta.name[0] != '\0') {
      info_log("Mali: add counter #%zu enum=%d name=%s units=%s", added + 1,
               static_cast<int>(c), meta.name,
               (meta.units && meta.units[0] != '\0') ? meta.units : "<none>");
    } else {
      info_log("Mali: add counter #%zu enum=%d name=<empty>", added + 1,
               static_cast<int>(c));
    }
    ++added;
  }
  info_log("Mali: counter registration summary added=%zu", added);

  if (added == 0) {
    error_log("Mali: no counters could be registered for this GPU config");
    return false;
  }

  auto sampler = std::make_unique<hwcpipe::sampler<>>(cfg);
  if (!sampler || !*sampler) {
    error_log("Mali: hwcpipe::sampler construction failed");
    return false;
  }

  std::error_code ec = sampler->start_sampling();
  if (ec) {
    error_log("Mali: start_sampling failed: %s", ec.message().c_str());
    return false;
  }

  impl_->sampler = std::move(sampler);
  impl_->reader = std::make_unique<MaliHwcpipeReader>(impl_->sampler.get());
  impl_->metric_bindings.clear();

  int next_group_id = 1;
  int next_metric_id = 1;
  int group_count = 0;
  for (auto &group : impl_->metrics_root->metric_groups()) {
    ++group_count;
    const int group_metric_start = next_metric_id;
    for (auto &metric : group.label_metrics()) {
      if (!metric) {
        continue;
      }
      metric->set_reader(impl_->reader.get());
      impl_->metric_bindings.push_back(
          {next_group_id, next_metric_id, metric.get()});
      ++next_metric_id;
    }
    info_log("Mali: bind group id=%d name=%s metrics=%d", next_group_id,
             group.label_name().c_str(), next_metric_id - group_metric_start);
    ++next_group_id;
  }
  info_log("Mali: metrics tree summary groups=%d metrics=%zu", group_count,
           impl_->metric_bindings.size());

  info_log(
      "Mali: initialized product_id=%d family=%d vendor=%s metric_bindings=%zu",
      static_cast<int>(impl_->gpu.get_product_id()),
      static_cast<int>(impl_->gpu.get_gpu_family()), vendor_name_.c_str(),
      impl_->metric_bindings.size());

  return true;
}

void MaliGpuCounterBackend::append_group_infos(
    perfdeck::GpuCounter &result) const {
  if (!impl_ || !impl_->metrics_root) {
    return;
  }
  int next_group_id = 1;
  int next_metric_id = 1;
  for (const auto &group : impl_->metrics_root->metric_groups()) {
    auto *group_info = result.add_groupinfos();
    group_info->set_id(next_group_id);
    group_info->set_name(group.label_name());
    group_info->set_description(group.label_description());

    for (const auto &metric : group.label_metrics()) {
      if (!metric) {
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

void MaliGpuCounterBackend::append_metric_values(
    perfdeck::GpuCounter &result, double timespan_seconds) const {
  if (!impl_) {
    return;
  }
  for (const auto &binding : impl_->metric_bindings) {
    if (!binding.metric) {
      continue;
    }
    const auto key =
        std::make_pair(binding.group_info_id, binding.metric_info_id);
    if (active_gpu_metrics_.count(key) == 0U) {
      continue;
    }
    double value = 0.0;
    if (!binding.metric->get_computed_value(value, timespan_seconds) ||
        !std::isfinite(value)) {
      continue;
    }
    auto *metric = result.add_metrics();
    metric->set_groupid(binding.group_info_id);
    metric->set_metricid(binding.metric_info_id);
    metric->set_value(value);
  }
}

bool MaliGpuCounterBackend::update(perfdeck::GpuCounter &result) {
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

  std::error_code ec = impl_->sampler->sample_now();
  if (ec) {
    error_log("Mali: sample_now failed: %s", ec.message().c_str());
    return false;
  }

  const auto now = std::chrono::steady_clock::now();
  double timespan_seconds = 0.0;
  if (impl_->has_last_sample_time) {
    timespan_seconds =
        std::chrono::duration<double>(now - impl_->last_sample_time).count();
  }
  impl_->last_sample_time = now;
  impl_->has_last_sample_time = true;

  append_metric_values(result, timespan_seconds);
  if (should_send_group_infos) {
    group_infos_sent_ = true;
  }
  return true;
}

bool MaliGpuCounterBackend::get_group_infos(
    perfdeck::GetGpuCounterInfoRsp &rsp) {
  rsp.Clear();

  perfdeck::GpuCounter temp;
  append_group_infos(temp);
  for (const auto &group : temp.groupinfos()) {
    rsp.add_groupinfos()->CopyFrom(group);
  }
  return true;
}
