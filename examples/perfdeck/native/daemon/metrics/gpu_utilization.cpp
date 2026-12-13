#include "gpu_utilization.h"

#include "file_util.h"
#include "log.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <cstdio>

namespace {

int common_gpu_load_parser(FILE* file, float& load) {
  if (std::fscanf(file, "%f", &load) == 1) {
    return 0;
  }
  return 1;
}

int qcom_gpu_load_parser(FILE* file, float& load) {
  unsigned used = 0;
  unsigned total = 0;
  if (std::fscanf(file, "%u %u", &used, &total) == 2) {
    if (total == 0) {
      load = 0.0F;
    } else {
      load = static_cast<float>(used) / static_cast<float>(total) * 100.0F;
    }
    return 0;
  }
  return 1;
}

int mali_gpu_load_parser(FILE* file, float& load) {
  if (std::fscanf(file, "gpu/cljs0/cljs1=%f/", &load) == 1) {
    return 0;
  }
  return 1;
}

using GpuLoadParserFn = int (*)(FILE*, float&);

struct GpuLoadSource {
  const char* path;
  GpuLoadParserFn parse;
};

const GpuLoadSource kGpuLoadSources[] = {
    {"/sys/class/kgsl/kgsl-3d0/gpubusy", qcom_gpu_load_parser},
    {"/sys/devices/platform/gpusysfs/gpu_busy", common_gpu_load_parser},
    {"/sys/kernel/gpu/gpu_busy", common_gpu_load_parser},
    {"/sys/devices/platform/mali.0/utilization", mali_gpu_load_parser},
    {"/proc/mali/utilization", mali_gpu_load_parser},
    {"/sys/kernel/ged/hal/gpu_utilization", common_gpu_load_parser},
};

constexpr size_t kNumSources =
    sizeof(kGpuLoadSources) / sizeof(kGpuLoadSources[0]);

int try_read_load(const GpuLoadSource& src, float& load) {
  file_ptr fp = util_fopen(src.path, "r");
  if (!fp) {
    return 1;
  }
  return src.parse(fp.get(), load);
}

}  // namespace

void GpuUtilizationStat::enable() {
  std::lock_guard<std::mutex> lock(mutex_);
  enabled_ = true;
  detected_ = false;
  backend_index_ = -1;
}

void GpuUtilizationStat::disable() {
  std::lock_guard<std::mutex> lock(mutex_);
  enabled_ = false;
}

void GpuUtilizationStat::detect_backend_locked() {
  if (detected_) {
    return;
  }
  detected_ = true;
  float probe = 0.0F;
  for (size_t i = 0; i < kNumSources; ++i) {
    if (try_read_load(kGpuLoadSources[i], probe) == 0) {
      backend_index_ = static_cast<int>(i);
      info_log("gpu_utilization: using source %s", kGpuLoadSources[i].path);
      return;
    }
  }
  info_log("gpu_utilization: no sysfs/proc source available");
}

bool GpuUtilizationStat::read_gpu_load(float& load_out) {
  if (backend_index_ < 0 ||
      backend_index_ >= static_cast<int>(kNumSources)) {
    return false;
  }
  const GpuLoadSource& src =
      kGpuLoadSources[static_cast<size_t>(backend_index_)];
  if (try_read_load(src, load_out) != 0) {
    return false;
  }
  if (load_out > 100.0F) {
    load_out = 100.0F;
  }
  return true;
}

void GpuUtilizationStat::update(perfdeck::Performance& perf) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (!enabled_) {
    return;
  }

  detect_backend_locked();
  if (backend_index_ < 0) {
    return;
  }
  float load = 0.0F;
  if (!read_gpu_load(load)) {
    return;
  }
  perf.mutable_gpuutilization()->set_utilization(load);
}
