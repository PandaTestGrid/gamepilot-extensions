#include "temperature.h"

#include "../file_util.h"
#include "../log.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <dirent.h>
#include <mutex>
#include <string>

namespace {

struct TempConf {
  bool valid = false;
  std::string path;
  int divisor = 1;
};

bool g_temperature_available = false;
std::array<TempConf, TemperatureStat::TYPE_MAX> g_temp_conf{};

int detect_divisor(int value) {
  int divisor = 1;
  while (value / divisor > 100) {
    divisor *= 10;
  }
  return divisor;
}

void right_trim(std::string &s) {
  s.erase(std::find_if(s.rbegin(), s.rend(),
                       [](unsigned char ch) { return !std::isspace(ch); })
              .base(),
          s.end());
}

int read_int_value(const char *path) {
  if (!path) {
    return 0;
  }
  char buf[256] = {};
  file_ptr fp = util_fopen(path, "r");
  if (fp && fgets(buf, sizeof(buf), fp.get())) {
    return atoi(buf);
  }
  return 0;
}

void init_temperature_once() {
  static std::once_flag init_once;
  std::call_once(init_once, [] {
    g_temperature_available = false;
    const auto detect_type = [](const std::string &name,
                                TemperatureStat::TempType &out) -> bool {
      static constexpr const char *kCpuTypes[] = {
          "cpuss-0-usr",      "cpuss0-usr",       "cpuss-0",
          "tsens_tz_sensor0", "tsens_tz_sensor1", "apc0-cpu0-usr",
          "cpu0-gold-usr",    "cluster1",         "cluster0",
          "mtktscpu",
      };
      static constexpr const char *kGpuTypes[] = {
          "gpuss-0-usr", "gpu0-usr", "gpuss-0", "gpu-usr", "gpu",
      };
      static constexpr const char *kBatteryTypes[] = {"battery", "Battery",
                                                      "mtktsbattery"};
      for (const char *v : kCpuTypes) {
        if (name == v) {
          out = TemperatureStat::TYPE_CPU;
          return true;
        }
      }
      for (const char *v : kGpuTypes) {
        if (name == v) {
          out = TemperatureStat::TYPE_GPU;
          return true;
        }
      }
      for (const char *v : kBatteryTypes) {
        if (name == v) {
          out = TemperatureStat::TYPE_BATTERY;
          return true;
        }
      }
      return false;
    };

    const std::array<const char *, 2> dirs = {{
        "/sys/devices/virtual/thermal",
        "/sys/class/thermal",
    }};

    for (const char *dir : dirs) {
      DIR *dp = opendir(dir);
      if (!dp) {
        continue;
      }
      std::string seen_types;
      dirent *ent = nullptr;
      while ((ent = readdir(dp)) != nullptr) {
        if (strncmp(ent->d_name, "thermal_zone", 12) != 0) {
          continue;
        }
        char type_path[512] = {};
        snprintf(type_path, sizeof(type_path), "%s/%s/type", dir, ent->d_name);
        char type_buf[256] = {};
        file_ptr tf = util_fopen(type_path, "r");
        if (!tf || !fgets(type_buf, sizeof(type_buf), tf.get())) {
          continue;
        }
        std::string type(type_buf);
        right_trim(type);
        seen_types.append(type).append(",");

        TemperatureStat::TempType matched_type = TemperatureStat::TYPE_CPU;
        if (!detect_type(type, matched_type)) {
          continue;
        }
        const int type_idx = static_cast<int>(matched_type);
        TempConf &conf = g_temp_conf[static_cast<size_t>(type_idx)];
        if (conf.valid) {
          continue;
        }

        char temp_path[512] = {};
        snprintf(temp_path, sizeof(temp_path), "%s/%s/temp", dir, ent->d_name);
        const int raw = read_int_value(temp_path);
        if (raw <= 0) {
          continue;
        }
        conf.valid = true;
        conf.path = temp_path;
        conf.divisor = detect_divisor(raw);
        g_temperature_available = true;
      }
      closedir(dp);
      if (!seen_types.empty()) {
        debug_log("TemperatureStat detected thermal types: %s",
                  seen_types.c_str());
      }
    }

    if (!g_temperature_available) {
      info_log("TemperatureStat unavailable: no usable thermal zone found");
    }
  });
}

} // namespace

TemperatureStat::TemperatureStat() { check_available(); }

TemperatureStat::~TemperatureStat() = default;

void TemperatureStat::check_available() { init_temperature_once(); }

bool TemperatureStat::get_temperature(TempType type, int &temp_celsius) {
  temp_celsius = 0;
  check_available();
  const int idx = static_cast<int>(type);
  if (idx < 0 || idx >= TYPE_MAX) {
    return false;
  }
  if (!g_temperature_available) {
    return false;
  }
  const TempConf &conf = g_temp_conf[static_cast<size_t>(idx)];
  if (!conf.valid || conf.path.empty()) {
    return false;
  }
  const int raw = read_int_value(conf.path.c_str());
  if (raw <= 0) {
    return false;
  }
  temp_celsius = raw / std::max(1, conf.divisor);
  return true;
}

void TemperatureStat::enable() { enabled_ = true; }

void TemperatureStat::disable() { enabled_ = false; }

void TemperatureStat::update(perfdeck::Performance &perf) {
  if (!enabled_) {
    return;
  }
  int t = 0;
  bool has_cpu = false;
  bool has_gpu = false;
  bool has_battery = false;
  if (get_temperature(TYPE_CPU, t)) {
    cpu_temp_c_ = t;
    has_cpu = true;
  }
  if (get_temperature(TYPE_GPU, t)) {
    gpu_temp_c_ = t;
    has_gpu = true;
  }
  if (get_temperature(TYPE_BATTERY, t)) {
    battery_temp_c_ = t;
    has_battery = true;
  }
  if (!has_cpu && !has_gpu && !has_battery) {
    return;
  }
  perfdeck::Temperature *temp = perf.mutable_temperature();
  temp->set_cputemp(cpu_temp_c_);
  temp->set_gputemp(gpu_temp_c_);
  temp->set_batterytemp(battery_temp_c_);
}
