#include "gpu_counter_stat.h"

#include "../file_util.h"
#include "../log.h"
#include "../protobuf/PerfDeckMessage.pb.h"
#include "adreno/adreno_gpu_counter_backend.h"
#include "mali/mali_gpu_counter_backend.h"
#include <cctype>
#include <cstring>
#include <unistd.h>

GpuCounterStat::GpuCounterStat() { check_available(); }

GpuCounterStat::~GpuCounterStat() = default;

void GpuCounterStat::enable() {
  enabled_ = true;
  if (!backend_) {
    return;
  }
  backend_->enable();
  backend_->clear_gpu_registered_metrics_state();
  for (const auto &p : selected_metrics_) {
    backend_->apply_gpu_metric(true, p.first, p.second);
  }
}

void GpuCounterStat::disable() {
  enabled_ = false;
  if (backend_) {
    backend_->disable();
  }
}

void GpuCounterStat::update(perfdeck::Performance &perf) {
  if (!enabled_) {
    return;
  }
  perfdeck::GpuCounter counter;
  if (update(counter) == 0) {
    perf.mutable_gpucounter()->CopyFrom(counter);
  }
}

void GpuCounterStat::check_available() {
  if (had_check_)
    return;
  had_check_ = true;

  detect_gpu_info();
  switch (vendor_) {
  case GpuVendor::adreno:
    backend_ = std::make_unique<AdrenoGpuCounterBackend>(vendor_name_);
    info_log("Adreno GPU counter backend created: %s", vendor_name_.c_str());
    break;
  case GpuVendor::mali:
    backend_ = std::make_unique<MaliGpuCounterBackend>(vendor_name_);
    info_log("Mali GPU counter backend created: %s", vendor_name_.c_str());
    break;
  case GpuVendor::unknown:
    break;
  }
  if (!backend_) {
    return;
  }
  backend_->clear_gpu_registered_metrics_state();
  for (const auto &p : selected_metrics_) {
    backend_->apply_gpu_metric(true, p.first, p.second);
  }
}

void GpuCounterStat::detect_gpu_info() {
  vendor_ = GpuVendor::unknown;

  char buf[4096];
  auto fp = util_popen("dumpsys SurfaceFlinger", "r");
  if (fp) {
    while (fgets(buf, sizeof(buf), fp.get())) {
      if (strstr(buf, "GLES:")) {
        info_log("GPU info: %s", buf);

        if (strstr(buf, "Qualcomm"))
          vendor_ = GpuVendor::adreno;
        if (strstr(buf, "Mali"))
          vendor_ = GpuVendor::mali;

        char *vendor_name_begin = strstr(buf, ",");
        if (vendor_name_begin) {
          ++vendor_name_begin;
          while (*vendor_name_begin != '\0' && isspace(*vendor_name_begin))
            ++vendor_name_begin;

          char *vendor_name_end = strstr(vendor_name_begin, ",");
          if (vendor_name_end) {
            while (vendor_name_end - 1 >= buf &&
                   isspace(*(vendor_name_end - 1)))
              --vendor_name_end;
            if (vendor_name_end > vendor_name_begin) {
              vendor_name_.assign(vendor_name_begin,
                                  vendor_name_end - vendor_name_begin);
              info_log("GPU name: %s", vendor_name_.c_str());
            }
          }
        }
        break;
      }
    }
  } else {
    error_log("failed to run dumpsys SurfaceFlinger");
  }
}

int GpuCounterStat::update(perfdeck::GpuCounter &result) {
  if (!enabled_) {
    result.Clear();
    return 0;
  }

  if (!had_check_) {
    check_available();
  }

  if (!backend_) {
    result.Clear();
    return 0;
  }

  if (!backend_->update(result)) {
    result.Clear();
  }
  return 0;
}

bool GpuCounterStat::get_group_infos(perfdeck::GetGpuCounterInfoRsp &rsp) {
  rsp.Clear();
  if (!had_check_) {
    check_available();
  }
  if (!backend_) {
    return false;
  }
  return backend_->get_group_infos(rsp);
}

void GpuCounterStat::apply_gpu_metric(bool enable, int32_t group_id,
                                      int32_t metric_id) {
  const auto key = std::make_pair(group_id, metric_id);
  if (enable) {
    selected_metrics_.insert(key);
  } else {
    selected_metrics_.erase(key);
  }
  if (!backend_ || !enabled_) {
    return;
  }
  backend_->apply_gpu_metric(enable, group_id, metric_id);
}

void GpuCounterStat::reset() {
  if (!backend_) {
    return;
  }
  backend_->clear_gpu_registered_metrics_state();
  for (const auto &p : selected_metrics_) {
    backend_->apply_gpu_metric(true, p.first, p.second);
  }
}
