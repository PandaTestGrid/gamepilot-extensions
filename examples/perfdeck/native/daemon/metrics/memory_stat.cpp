#include "memory_stat.h"

#include "device_util.h"
#include "dex_client.h"
#include "file_util.h"
#include "log.h"
#include "protobuf/PerfDeckMessage.pb.h"
#include "time_util.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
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

int64_t query_pss_via_dex(const std::vector<int>& pids) {
  if (pids.empty())
    return -1;

  std::string req = "GET_MEMORY:";
  for (size_t i = 0; i < pids.size(); ++i) {
    if (i > 0)
      req += ',';
    req += std::to_string(pids[i]);
  }

  std::string resp = DexClient::query(req);
  if (resp.empty())
    return -1;
  if (resp.rfind("err:", 0) == 0)
    return -1;

  char* end = nullptr;
  int64_t pss_kb = std::strtoll(resp.c_str(), &end, 10);
  if (end == resp.c_str() || pss_kb < 0)
    return -1;
  return pss_kb;
}

int64_t read_pss_smaps_rollup(int pid) {
  char path[64];
  snprintf(path, sizeof(path), "/proc/%d/smaps_rollup", pid);
  FILE* fp = fopen(path, "r");
  if (!fp)
    return -1;

  char buf[128];
  int64_t pss_kb = -1;
  while (fgets(buf, sizeof(buf), fp)) {
    long long kb = 0;
    if (sscanf(buf, "Pss: %lld kB", &kb) == 1) {
      pss_kb = kb;
      break;
    }
  }
  fclose(fp);
  return pss_kb;
}

int64_t query_pss_via_smaps_rollup(const std::vector<int>& pids) {
  int64_t total = 0;
  bool any = false;
  for (int pid : pids) {
    int64_t pss = read_pss_smaps_rollup(pid);
    if (pss >= 0) {
      total += pss;
      any = true;
    }
  }
  return any ? total : -1;
}

int64_t read_pss_smaps(int pid) {
  char path[64];
  snprintf(path, sizeof(path), "/proc/%d/smaps", pid);
  FILE* fp = fopen(path, "r");
  if (!fp)
    return -1;

  char buf[128];
  int64_t total_kb = 0;
  bool any = false;
  while (fgets(buf, sizeof(buf), fp)) {
    long long kb = 0;
    if (sscanf(buf, "Pss: %lld kB", &kb) == 1) {
      total_kb += kb;
      any = true;
    }
  }
  fclose(fp);
  return any ? total_kb : -1;
}

int64_t query_pss_via_smaps(const std::vector<int>& pids) {
  int64_t total = 0;
  bool any = false;
  for (int pid : pids) {
    int64_t pss = read_pss_smaps(pid);
    if (pss >= 0) {
      total += pss;
      any = true;
    }
  }
  return any ? total : -1;
}

int64_t read_pss_dumpsys(int pid) {
  char cmd[256];
  if (android_sdk_version() >= 27) {
    snprintf(cmd, sizeof(cmd),
             "dumpsys meminfo --local --checkin %d 2>/dev/null", pid);
  } else {
    snprintf(cmd, sizeof(cmd),
             "dumpsys meminfo --checkin %d 2>/dev/null", pid);
  }
  pipe_ptr fp = util_popen(cmd, "r");
  if (!fp)
    return -1;

  char buf[4096];
  while (fgets(buf, sizeof(buf), fp.get())) {
    if (strncmp(buf, "time,", 5) == 0)
      break;
  }
  if (!fgets(buf, sizeof(buf), fp.get()))
    return -1;

  int ver = atoi(buf);
  if (ver < 3 || ver > 4)
    return -1;

  char* p = buf;
  for (int i = 0; i < 18; ++i) {
    p = strchr(p, ',');
    if (!p)
      return -1;
    ++p;
  }
  long long kb = 0;
  if (sscanf(p, "%lld", &kb) == 1 && kb > 0) {
    return kb;
  }
  return -1;
}

int64_t query_pss_via_dumpsys(const std::vector<int>& pids) {
  int64_t total = 0;
  bool any = false;
  for (int pid : pids) {
    int64_t pss = read_pss_dumpsys(pid);
    if (pss > 0) {
      total += pss;
      any = true;
    }
  }
  return any ? total : -1;
}

}  // namespace

void MemoryStat::set_package_name(const std::string& package_name) {
  std::lock_guard<std::mutex> lock(mutex_);
  package_name_ = package_name;
  backend_ = MemoryBackend::unknown;

  std::vector<int> pids = find_pids();
  if (!pids.empty()) {
    detect_backend_locked(pids);
  }
}

void MemoryStat::enable() {
  std::lock_guard<std::mutex> lock(mutex_);
  enabled_ = true;
  backend_ = MemoryBackend::unknown;
}

void MemoryStat::disable() {
  std::lock_guard<std::mutex> lock(mutex_);
  enabled_ = false;
}

std::vector<int> MemoryStat::find_pids() const {
  std::vector<int> pids;
  DIR* dir = opendir("/proc");
  if (!dir)
    return pids;

  const std::string prefix = package_name_ + ":";
  struct dirent* entry;
  while ((entry = readdir(dir)) != nullptr) {
    char* end;
    int pid = static_cast<int>(strtol(entry->d_name, &end, 10));
    if (*end != '\0' || pid <= 0)
      continue;

    std::string name = read_cmdline(pid);
    if (name == package_name_ || name.find(prefix) == 0) {
      pids.push_back(pid);
    }
  }
  closedir(dir);
  return pids;
}

void MemoryStat::detect_backend_locked(const std::vector<int>& pids) {
  if (pids.empty())
    return;
  const int probe_pid = pids[0];

  if (read_pss_smaps_rollup(probe_pid) >= 0) {
    backend_ = MemoryBackend::smaps_rollup;
    info_log("memory: backend = smaps_rollup");
    return;
  }
  if (read_pss_smaps(probe_pid) >= 0) {
    backend_ = MemoryBackend::smaps;
    info_log("memory: backend = smaps");
    return;
  }
  if (android_sdk_version() < 29) {
    if (query_pss_via_dex(pids) >= 0) {
      backend_ = MemoryBackend::dex;
      info_log("memory: backend = dex");
      return;
    }
    info_log("memory: dex unavailable, falling back to dumpsys");
  }
  if (query_pss_via_dumpsys(pids) >= 0) {
    backend_ = MemoryBackend::dumpsys;
    info_log("memory: backend = dumpsys");
    return;
  }
  backend_ = MemoryBackend::unavailable;
  error_log("memory: no backend available");
}

int64_t MemoryStat::read_pss_locked(const std::vector<int>& pids) const {
  switch (backend_) {
    case MemoryBackend::smaps_rollup:
      return query_pss_via_smaps_rollup(pids);
    case MemoryBackend::smaps:
      return query_pss_via_smaps(pids);
    case MemoryBackend::dex:
      return query_pss_via_dex(pids);
    case MemoryBackend::dumpsys:
      return query_pss_via_dumpsys(pids);
    default:
      return -1;
  }
}

void MemoryStat::update(perfdeck::Performance& perf) {
  std::lock_guard<std::mutex> lock(mutex_);
  if (!enabled_ || package_name_.empty())
    return;

  std::vector<int> pids = find_pids();
  if (pids.empty()) {
    debug_log("memory: no pids found for %s", package_name_.c_str());
    return;
  }

  if (backend_ == MemoryBackend::unknown) {
    detect_backend_locked(pids);
  }
  if (backend_ == MemoryBackend::unavailable)
    return;

  int64_t pss_kb = read_pss_locked(pids);
  if (pss_kb <= 0) {
    debug_log("memory: read failed for %s", package_name_.c_str());
    return;
  }

  perf.mutable_memory()->set_psskb(pss_kb);
}
