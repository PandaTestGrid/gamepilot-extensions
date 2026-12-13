#include "cpu_stat.h"

#include "file_util.h"
#include "log.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <set>
#include <sys/types.h>

namespace {

std::string read_cmdline(int pid) {
  char path[64];
  snprintf(path, sizeof(path), "/proc/%d/cmdline", pid);
  FILE* fp = fopen(path, "r");
  if (!fp)
    return {};
  char buf[256]{};
  fgets(buf, sizeof(buf), fp);
  fclose(fp);
  return std::string(buf);
}

bool parse_process_stat_busy(const char* buf, uint64_t& utime, uint64_t& stime) {
  const char* close_paren = strrchr(buf, ')');
  if (close_paren == nullptr) {
    return false;
  }
  // /proc/pid/stat: after ") " come state and fields; utime=14, stime=15
  unsigned long ut = 0;
  unsigned long st = 0;
  if (sscanf(close_paren + 1, " %*c %*d %*d %*d %*d %*d %*u %*lu %*lu %*lu %*lu %lu %lu",
             &ut, &st) != 2) {
    return false;
  }
  utime = ut;
  stime = st;
  return true;
}

double clamp_percent(double value) {
  if (value < 0.0) {
    return 0.0;
  }
  if (value > 100.0) {
    return 100.0;
  }
  return value;
}

std::vector<int> parse_cpu_id_list(const char* text) {
  std::vector<int> ids;
  if (text == nullptr || text[0] == '\0') {
    return ids;
  }
  const char* p = text;
  while (*p != '\0') {
    while (*p != '\0' && !std::isdigit(static_cast<unsigned char>(*p))) {
      ++p;
    }
    if (*p == '\0') {
      break;
    }
    char* end = nullptr;
    const int start = static_cast<int>(strtol(p, &end, 10));
    p = end;
    int stop = start;
    if (*p == '-') {
      ++p;
      stop = static_cast<int>(strtol(p, &end, 10));
      p = end;
    }
    if (stop < start) {
      continue;
    }
    for (int id = start; id <= stop; ++id) {
      ids.push_back(id);
    }
  }
  std::sort(ids.begin(), ids.end());
  ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
  return ids;
}

bool is_core_online(int core_id) {
  char path[128];
  snprintf(path, sizeof(path), "/sys/devices/system/cpu/cpu%d/online", core_id);
  file_ptr fp = util_fopen(path, "r");
  if (!fp) {
    return true;
  }
  char ch = 0;
  if (fread(&ch, 1, 1, fp.get()) == 1 && ch == '0') {
    return false;
  }
  return true;
}

int32_t read_core_freq_mhz(int core_id) {
  static const char* kPaths[] = {
      "/sys/devices/system/cpu/cpu%d/cpufreq/scaling_cur_freq",
      "/sys/devices/system/cpu/cpu%d/cpufreq/cpuinfo_cur_freq",
  };
  char path[160];
  for (const char* fmt : kPaths) {
    snprintf(path, sizeof(path), fmt, core_id);
    file_ptr fp = util_fopen(path, "r");
    if (!fp) {
      continue;
    }
    unsigned long raw = 0;
    if (fscanf(fp.get(), "%lu", &raw) != 1) {
      continue;
    }
    if (raw > 10UL * 1000UL * 1000UL) {
      return static_cast<int32_t>(raw / (1000UL * 1000UL));
    }
    if (raw > 10UL * 1000UL) {
      return static_cast<int32_t>(raw / 1000UL);
    }
    return static_cast<int32_t>(raw);
  }
  return 0;
}

}  // namespace

void CpuStat::set_package_name(const std::string& package_name) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (package_name_ != package_name) {
    package_name_ = package_name;
    reset_baseline_locked();
  }
}

void CpuStat::enable() {
  std::lock_guard<std::mutex> lock(mutex_);
  enabled_ = true;
  reset_baseline_locked();
}

void CpuStat::disable() {
  std::lock_guard<std::mutex> lock(mutex_);
  enabled_ = false;
  reset_baseline_locked();
}

void CpuStat::reset_baseline_locked() {
  has_baseline_ = false;
  prev_total_ = {};
  prev_cores_.clear();
  prev_process_busy_ = 0;
  prev_pids_.clear();
}

std::vector<int> CpuStat::find_pids() const {
  std::vector<int> pids;
  if (package_name_.empty()) {
    return pids;
  }
  DIR* dir = opendir("/proc");
  if (!dir) {
    return pids;
  }

  const std::string prefix = package_name_ + ":";
  struct dirent* entry = nullptr;
  while ((entry = readdir(dir)) != nullptr) {
    char* end = nullptr;
    int pid = static_cast<int>(strtol(entry->d_name, &end, 10));
    if (*end != '\0' || pid <= 0) {
      continue;
    }
    std::string name = read_cmdline(pid);
    if (name == package_name_ || name.find(prefix) == 0) {
      pids.push_back(pid);
    }
  }
  closedir(dir);
  return pids;
}

std::vector<int> CpuStat::read_present_core_ids() const {
  file_ptr fp = util_fopen("/sys/devices/system/cpu/present", "r");
  if (!fp) {
    fp = util_fopen("/sys/devices/system/cpu/possible", "r");
  }
  if (!fp) {
    return {};
  }
  char buf[128] = {};
  if (fgets(buf, sizeof(buf), fp.get()) == nullptr) {
    return {};
  }
  return parse_cpu_id_list(buf);
}

bool CpuStat::read_cpu_times(CpuTimes& total, std::map<int, CpuTimes>& cores) const {
  cores.clear();
  file_ptr fp = util_fopen("/proc/stat", "r");
  if (!fp) {
    return false;
  }
  char line[256] = {};
  bool have_total = false;
  while (fgets(line, sizeof(line), fp.get()) != nullptr) {
    if (strncmp(line, "cpu", 3) != 0) {
      break;
    }
    unsigned long user = 0, nice = 0, system = 0, idle = 0, iowait = 0, irq = 0,
                  softirq = 0;
    if (line[3] == ' ' || line[3] == '\t') {
      if (sscanf(line, "cpu  %lu %lu %lu %lu %lu %lu %lu", &user, &nice, &system,
                 &idle, &iowait, &irq, &softirq) != 7) {
        continue;
      }
      total.user = user;
      total.nice = nice;
      total.system = system;
      total.idle = idle;
      total.iowait = iowait;
      total.irq = irq;
      total.softirq = softirq;
      have_total = total.total() > 0;
      continue;
    }
    if (!std::isdigit(static_cast<unsigned char>(line[3]))) {
      continue;
    }
    int core_id = -1;
    if (sscanf(line, "cpu%d %lu %lu %lu %lu %lu %lu %lu", &core_id, &user, &nice,
               &system, &idle, &iowait, &irq, &softirq) != 8) {
      continue;
    }
    if (core_id < 0) {
      continue;
    }
    CpuTimes& out = cores[core_id];
    out.user = user;
    out.nice = nice;
    out.system = system;
    out.idle = idle;
    out.iowait = iowait;
    out.irq = irq;
    out.softirq = softirq;
  }
  return have_total;
}

bool CpuStat::read_process_times(const std::vector<int>& pids,
                                 uint64_t& out_busy) const {
  out_busy = 0;
  bool any = false;
  for (int pid : pids) {
    char path[64];
    snprintf(path, sizeof(path), "/proc/%d/stat", pid);
    file_ptr fp = util_fopen(path, "r");
    if (!fp) {
      continue;
    }
    char buf[512] = {};
    if (fgets(buf, sizeof(buf), fp.get()) == nullptr) {
      continue;
    }
    uint64_t utime = 0;
    uint64_t stime = 0;
    if (!parse_process_stat_busy(buf, utime, stime)) {
      continue;
    }
    out_busy += utime + stime;
    any = true;
  }
  return any;
}

void CpuStat::update(perfdeck::Performance& perf) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (!enabled_) {
    return;
  }

  CpuTimes now_total{};
  std::map<int, CpuTimes> now_cores;
  if (!read_cpu_times(now_total, now_cores)) {
    return;
  }

  std::vector<int> pids = find_pids();
  std::sort(pids.begin(), pids.end());
  uint64_t now_process_busy = 0;
  const bool have_process = read_process_times(pids, now_process_busy);

  if (!has_baseline_) {
    prev_total_ = now_total;
    prev_cores_ = now_cores;
    prev_process_busy_ = now_process_busy;
    prev_pids_ = pids;
    has_baseline_ = true;
    return;
  }

  const uint64_t total_delta = now_total.total() - prev_total_.total();
  if (total_delta == 0 || now_total.total() < prev_total_.total()) {
    prev_total_ = now_total;
    prev_cores_ = now_cores;
    prev_process_busy_ = now_process_busy;
    prev_pids_ = pids;
    return;
  }

  const uint64_t busy_delta = now_total.busy() >= prev_total_.busy()
                                  ? now_total.busy() - prev_total_.busy()
                                  : 0;
  const double total_usage = clamp_percent(static_cast<double>(busy_delta) *
                                           100.0 / static_cast<double>(total_delta));

  double app_usage = 0.0;
  if (have_process && !pids.empty() && pids == prev_pids_ &&
      now_process_busy >= prev_process_busy_) {
    app_usage = clamp_percent(
        static_cast<double>(now_process_busy - prev_process_busy_) * 100.0 /
        static_cast<double>(total_delta));
  }

  auto* usage = perf.mutable_cpuusage();
  usage->set_appusage(app_usage);
  usage->set_totalusage(total_usage);

  std::set<int> core_ids;
  for (int id : read_present_core_ids()) {
    core_ids.insert(id);
  }
  for (const auto& item : now_cores) {
    core_ids.insert(item.first);
  }
  for (const auto& item : prev_cores_) {
    core_ids.insert(item.first);
  }

  for (int core_id : core_ids) {
    auto* core = usage->add_cores();
    core->set_coreid(core_id);
    const auto now_it = now_cores.find(core_id);
    const auto prev_it = prev_cores_.find(core_id);
    const bool online = is_core_online(core_id);
    double core_usage = 0.0;
    if (online && now_it != now_cores.end() && prev_it != prev_cores_.end()) {
      const CpuTimes& prev = prev_it->second;
      const CpuTimes& now = now_it->second;
      if (now.total() >= prev.total()) {
        const uint64_t core_total_delta = now.total() - prev.total();
        if (core_total_delta > 0) {
          const uint64_t core_busy_delta =
              now.busy() >= prev.busy() ? now.busy() - prev.busy() : 0;
          core_usage = clamp_percent(static_cast<double>(core_busy_delta) *
                                     100.0 /
                                     static_cast<double>(core_total_delta));
        }
      }
    }
    core->set_usage(core_usage);
    core->set_frequencymhz(online ? read_core_freq_mhz(core_id) : 0);
  }

  prev_total_ = now_total;
  prev_cores_ = std::move(now_cores);
  prev_process_busy_ = now_process_busy;
  prev_pids_ = pids;
}
