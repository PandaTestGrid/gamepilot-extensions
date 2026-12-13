#include "power_stat.h"
#include "app_connection.h"
#include "dex_client.h"
#include "log.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>

namespace {

const char *const k_current_path_list[] = {
    "/sys/class/power_supply/battery/current_now",
    "/sys/class/power_supply/battery/batt_current_now",
    "/sys/class/power_supply/battery/batt_power_meter",
    "/sys/class/power_supply/battery/batt_current",
};
const char *const k_voltage_path_list[] = {
    "/sys/class/power_supply/battery/voltage_now",
};

const size_t k_current_path_count =
    sizeof(k_current_path_list) / sizeof(k_current_path_list[0]);
const size_t k_voltage_path_count =
    sizeof(k_voltage_path_list) / sizeof(k_voltage_path_list[0]);

const char k_voltage_key[] = "voltage:";
const char k_current_now_key[] = "current now:";

static char *match_line_key(char *line, const char *key) {
  char *p = line;
  while (*p == ' ' || *p == '\t')
    ++p;
  size_t key_len = strlen(key);
  if (strncmp(p, key, key_len) == 0) {
    return p + key_len;
  }
  return nullptr;
}

const char *power_impl_name(PowerImpl impl) {
  switch (impl) {
  case PowerImpl::NATIVE_SYS_PATH:
    return "NATIVE_SYS_PATH";
  case PowerImpl::DEX:
    return "DEX";
  case PowerImpl::SHELL_DUMP:
    return "SHELL_DUMP";
  case PowerImpl::APP:
    return "APP";
  case PowerImpl::UNAVAILABLE:
    return "UNAVAILABLE";
  default:
    return "unknown";
  }
}

static void fill_power_result(perfdeck::Power &result, int voltage_mv,
                              int current_ma) {
  result.Clear();
  result.set_volatage(voltage_mv / 1000.0);
  result.set_current(current_ma / 1000.0);
  result.set_power((voltage_mv / 1000.0) * (current_ma / 1000.0));
}

bool sys_path_available(const char **out_current, const char **out_voltage) {
  bool has_current = false;
  bool has_voltage = false;
  for (size_t i = 0; i < k_current_path_count; ++i) {
    if (access(k_current_path_list[i], R_OK) == 0) {
      *out_current = k_current_path_list[i];
      has_current = true;
      break;
    }
  }
  for (size_t i = 0; i < k_voltage_path_count; ++i) {
    if (access(k_voltage_path_list[i], R_OK) == 0) {
      *out_voltage = k_voltage_path_list[i];
      has_voltage = true;
      break;
    }
  }
  return has_current && has_voltage;
}

bool read_power_from_dex(double &voltage_v, double &current_a, double &power_w) {
  std::string resp = DexClient::query("GET_POWER");
  if (resp.empty())
    return false;
  size_t comma1 = resp.find(',');
  if (comma1 == std::string::npos)
    return false;
  size_t comma2 = resp.find(',', comma1 + 1);
  if (comma2 == std::string::npos)
    return false;
  double v = std::atof(resp.substr(0, comma1).c_str());
  double a = std::atof(resp.substr(comma1 + 1, comma2 - comma1 - 1).c_str());
  double w = std::atof(resp.substr(comma2 + 1).c_str());
  if (v <= 0.0 && a <= 0.0)
    return false;
  voltage_v = v;
  current_a = a;
  power_w = w;
  return true;
}

bool dex_power_available() {
  double v = 0, a = 0, w = 0;
  return read_power_from_dex(v, a, w);
}

bool shell_dump_available() {
  FILE *fp = popen("dumpsys battery 2>/dev/null", "r");
  if (!fp)
    fp = popen("dumpsys batteryproperties 2>/dev/null", "r");
  if (!fp)
    return false;
  char buf[512];
  bool has_voltage = false;
  bool has_current = false;
  while (fgets(buf, sizeof(buf), fp) != nullptr) {
    if (!has_voltage && match_line_key(buf, k_voltage_key))
      has_voltage = true;
    if (!has_current && match_line_key(buf, k_current_now_key))
      has_current = true;
    if (has_voltage && has_current)
      break;
  }
  pclose(fp);
  return has_voltage && has_current;
}

} // namespace

PowerStat::PowerStat() { check_available(); }

void PowerStat::enable() { enabled_ = true; }

void PowerStat::disable() { enabled_ = false; }

void PowerStat::update(perfdeck::Performance &perf) {
  if (!enabled_) {
    return;
  }
  perfdeck::Power power;
  if (update(power) == 0) {
    perf.mutable_power()->CopyFrom(power);
  }
}

void PowerStat::check_available() {
  if (had_check_)
    return;
  had_check_ = true;

  // 1. native_sys_path: 直接读 sysfs 文件
  if (sys_path_available(&current_path_, &voltage_path_)) {
    info_log("PowerStat: NATIVE_SYS_PATH available (current=%s, voltage=%s)",
             current_path_, voltage_path_);
    impl_ = PowerImpl::NATIVE_SYS_PATH;
    return;
  }
  info_log("PowerStat: NATIVE_SYS_PATH unavailable");
  current_path_ = nullptr;
  voltage_path_ = nullptr;

  // 2. dex: 通过 dex 进程 GET_POWER 获取
  if (dex_power_available()) {
    info_log("PowerStat: DEX available");
    impl_ = PowerImpl::DEX;
    return;
  }
  info_log("PowerStat: DEX unavailable");

  // 3. shell_dump: dumpsys battery 解析
  if (shell_dump_available()) {
    info_log("PowerStat: SHELL_DUMP available");
    impl_ = PowerImpl::SHELL_DUMP;
    return;
  }
  info_log("PowerStat: SHELL_DUMP unavailable");

  // 4. app: 通过管道与 App 通信
  if (get_app_fd() >= 0) {
    info_log("PowerStat: APP available (fd=%d)", get_app_fd());
    impl_ = PowerImpl::APP;
    return;
  }
  info_log("PowerStat: APP unavailable (fd=%d)", get_app_fd());
  impl_ = PowerImpl::UNAVAILABLE;
}

PowerImpl PowerStat::get_impl() const { return impl_; }

void PowerStat::adjust_value(int &current_ma, int &voltage_mv) {
  int c = current_ma < 0 ? -current_ma : current_ma;
  int v = voltage_mv < 0 ? -voltage_mv : voltage_mv;
  if (c > 10000)
    c /= 1000;
  if (v > 10000)
    v /= 1000;
  current_ma = c;
  voltage_mv = v;
}

bool PowerStat::update_from_sys_path(perfdeck::Power &result) {
  if (!current_path_ || !voltage_path_)
    return false;
  FILE *fcur = fopen(current_path_, "r");
  FILE *fvol = fopen(voltage_path_, "r");
  if (!fcur || !fvol) {
    if (fcur)
      fclose(fcur);
    if (fvol)
      fclose(fvol);
    return false;
  }
  int current_raw = 0;
  int voltage_raw = 0;
  if (fscanf(fcur, "%d", &current_raw) != 1)
    current_raw = 0;
  if (fscanf(fvol, "%d", &voltage_raw) != 1)
    voltage_raw = 0;
  fclose(fcur);
  fclose(fvol);
  int current_ma = current_raw;
  int voltage_mv = voltage_raw;
  adjust_value(current_ma, voltage_mv);
  fill_power_result(result, voltage_mv, current_ma);
  return true;
}

bool PowerStat::update_from_dex(perfdeck::Power &result) {
  double voltage_v = 0, current_a = 0, power_w = 0;
  if (!read_power_from_dex(voltage_v, current_a, power_w))
    return false;
  result.Clear();
  result.set_volatage(voltage_v);
  result.set_current(current_a);
  result.set_power(power_w);
  return true;
}

bool PowerStat::update_from_shell_dump(perfdeck::Power &result) {
  FILE *fp = popen("dumpsys battery 2>/dev/null", "r");
  if (!fp)
    fp = popen("dumpsys batteryproperties 2>/dev/null", "r");
  if (!fp)
    return false;
  char buf[512];
  int voltage_raw = 0;
  int current_raw = 0;
  bool has_voltage = false;
  bool has_current = false;
  while (fgets(buf, sizeof(buf), fp) != nullptr) {
    char *val = nullptr;
    if (!has_voltage && (val = match_line_key(buf, k_voltage_key)) != nullptr) {
      voltage_raw = atoi(val);
      has_voltage = true;
    }
    if (!has_current &&
        (val = match_line_key(buf, k_current_now_key)) != nullptr) {
      current_raw = atoi(val);
      has_current = true;
    }
    if (has_voltage && has_current)
      break;
  }
  pclose(fp);
  if (!has_voltage || !has_current)
    return false;
  int current_ma = current_raw;
  int voltage_mv = voltage_raw;
  adjust_value(current_ma, voltage_mv);
  fill_power_result(result, voltage_mv, current_ma);
  return true;
}

void PowerStat::data_post_process(perfdeck::Power &result) {
  // 部分机型上报的电压为实际一半，需乘 2
  // 可通过 getprop ro.product.model 识别机型，与已知列表匹配后应用
  FILE *fp = popen("getprop ro.product.model 2>/dev/null", "r");
  if (!fp)
    return;
  char model[64] = {};
  if (fgets(model, sizeof(model), fp) == nullptr) {
    pclose(fp);
    return;
  }
  pclose(fp);
  if (char *nl = strchr(model, '\n'))
    *nl = '\0';
  if (char *cr = strchr(model, '\r'))
    *cr = '\0';
  const char *double_voltage_models[] = {};
  const size_t n =
      sizeof(double_voltage_models) / sizeof(double_voltage_models[0]);
  for (size_t i = 0; i < n; ++i) {
    if (strstr(model, double_voltage_models[i]) != nullptr) {
      result.set_volatage(result.volatage() * 2.0);
      result.set_power(result.power() * 2.0);
      break;
    }
  }
}

bool PowerStat::update_from_app(perfdeck::Power &result) {
  if (get_app_fd() < 0)
    return false;
  const int timeout_ms = 3000;
  if (!send_get_power_req_wait_rsp(result, timeout_ms))
    return false;
  return true;
}

int PowerStat::update(perfdeck::Power &result) {
  if (!enabled_) {
    result.Clear();
    result.set_volatage(0.0);
    result.set_current(0.0);
    result.set_power(0.0);
    return 0;
  }

  if (impl_ == PowerImpl::UNAVAILABLE) {
    if (get_app_fd() >= 0) {
      info_log("PowerStat: APP available (fd=%d)", get_app_fd());
      impl_ = PowerImpl::APP;
    }
  }

  if (impl_ != logged_impl_) {
    info_log("PowerStat impl=%s", power_impl_name(impl_));
    logged_impl_ = impl_;
  }

  result.Clear();
  bool ok = false;
  switch (impl_) {
  case PowerImpl::NATIVE_SYS_PATH:
    ok = update_from_sys_path(result);
    break;
  case PowerImpl::DEX:
    ok = update_from_dex(result);
    break;
  case PowerImpl::SHELL_DUMP:
    ok = update_from_shell_dump(result);
    break;
  case PowerImpl::APP:
    ok = update_from_app(result);
    break;
  case PowerImpl::UNAVAILABLE:
    break;
  }
  if (ok) {
    data_post_process(result);
  } else {
    error_log("PowerStat update failed: impl=%s", power_impl_name(impl_));
    result.set_volatage(0.0);
    result.set_current(0.0);
    result.set_power(0.0);
  }
  return 0;
}
