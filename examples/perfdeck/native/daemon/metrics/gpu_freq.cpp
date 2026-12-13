#include "gpu_freq.h"

#include "../file_util.h"
#include "../log.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <array>
#include <cstdint>

namespace {

enum class FreqParseKind : uint8_t {
  kCommon = 0, // 单值：如 587000000 / 587000
  kMtk,        // 两值：如 "0 587000"
};

struct FreqPathConf {
  const char *path;
  FreqParseKind kind;
};

constexpr std::array<FreqPathConf, 10> kGpuFreqCandidates = {{
    {"/sys/devices/platform/host1x/gk20a.0/devfreq/gk20a.0/cur_freq",
     FreqParseKind::kCommon},
    {"/sys/devices/platform/host1x/gr3d/devfreq/gr3d/cur_freq",
     FreqParseKind::kCommon},
    {"/sys/kernel/debug/clock/gbus/rate", FreqParseKind::kCommon},
    {"/sys/class/kgsl/kgsl-3d0/gpuclk", FreqParseKind::kCommon},
    {"/sys/devices/platform/gpusysfs/gpu_clock", FreqParseKind::kCommon},
    {"/sys/kernel/gpu/gpu_clock", FreqParseKind::kCommon},
    {"/sys/devices/platform/mali.0/clock", FreqParseKind::kCommon},
    {"/proc/mali/cur_freq", FreqParseKind::kCommon},
    {"/sys/class/devfreq/gpufreq/cur_freq", FreqParseKind::kCommon},
    {"/sys/kernel/ged/hal/current_freqency", FreqParseKind::kMtk},
}};

bool g_had_check = false;
int g_freq_index = -1;

bool parse_freq_mhz(FILE *fp, FreqParseKind kind, uint32_t &mhz_out) {
  if (!fp) {
    return false;
  }
  uint32_t raw = 0;
  if (kind == FreqParseKind::kMtk) {
    if (fscanf(fp, "%*u %u", &raw) != 1) {
      return false;
    }
  } else {
    if (fscanf(fp, "%u", &raw) != 1) {
      return false;
    }
  }
  // 统一输出 MHz
  if (raw > 10U * 1000U * 1000U) { // Hz
    mhz_out = raw / (1000U * 1000U);
  } else if (raw > 10U * 1000U) { // kHz
    mhz_out = raw / 1000U;
  } else { // 已经是 MHz 或小值
    mhz_out = raw;
  }
  return true;
}

} // namespace

GpuFreqStat::GpuFreqStat() { check_available(); }

GpuFreqStat::~GpuFreqStat() = default;

void GpuFreqStat::check_available() {
  if (g_had_check) {
    return;
  }
  g_had_check = true;
  for (size_t i = 0; i < kGpuFreqCandidates.size(); ++i) {
    const auto &c = kGpuFreqCandidates[i];
    file_ptr fp = util_fopen(c.path, "r");
    uint32_t mhz = 0;
    if (fp && parse_freq_mhz(fp.get(), c.kind, mhz)) {
      g_freq_index = static_cast<int>(i);
      info_log("GpuFreqStat selected path: %s (init=%uMHz)", c.path, mhz);
      return;
    }
  }
  info_log("GpuFreqStat unavailable: no readable gpu clock path");
}

bool GpuFreqStat::read_gpu_freq_mhz(uint32_t &mhz_out) {
  check_available();
  if (g_freq_index < 0 ||
      g_freq_index >= static_cast<int>(kGpuFreqCandidates.size())) {
    return false;
  }
  const auto &c = kGpuFreqCandidates[static_cast<size_t>(g_freq_index)];
  file_ptr fp = util_fopen(c.path, "r");
  if (!fp) {
    return false;
  }
  return parse_freq_mhz(fp.get(), c.kind, mhz_out);
}

void GpuFreqStat::enable() { enabled_ = true; }

void GpuFreqStat::disable() { enabled_ = false; }

void GpuFreqStat::update(perfdeck::Performance &perf) {
  if (!enabled_) {
    return;
  }
  uint32_t mhz = 0;
  if (read_gpu_freq_mhz(mhz)) {
    last_gpu_freq_mhz_ = mhz;
  }
  if (last_gpu_freq_mhz_ > 0) {
    perf.mutable_gpufrequency()->set_gpufrequency(
        static_cast<int32_t>(last_gpu_freq_mhz_));
  }
}
