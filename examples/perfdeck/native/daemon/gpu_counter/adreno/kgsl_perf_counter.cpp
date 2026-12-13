#include "kgsl_perf_counter.h"
#include "../../file_util.h"
#include "../../log.h"
#include "msm_kgsl.h"

#include <cstring>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <unistd.h>

KgslPerfCounter::KgslPerfCounter() = default;

KgslPerfCounter::~KgslPerfCounter() { close(); }

bool KgslPerfCounter::open() {
  if (fd_ >= 0)
    return true;
  fd_ = ::open(kDevicePath, O_RDWR);
  if (fd_ < 0) {
    error_log("KgslPerfCounter: failed to open %s", kDevicePath);
    return false;
  }
  info_log("KgslPerfCounter: opened %s (fd=%d)", kDevicePath, fd_);

  // android12开始要设置这个文件为1才能读counter
  std::unique_ptr<FILE, decltype(&close_file)> perf_counter =
      util_fopen(kPerfcounterPath, "wb");
  if (!perf_counter) { 
    error_log("KgslPerfCounter: open perfcounter failed:%s", strerror(errno));
    return true;
  }
  fwrite("1", 1, 1, perf_counter.get());

  return true;
}

void KgslPerfCounter::close() {
  if (fd_ >= 0) {
    ::close(fd_);
    fd_ = -1;
  }
}

bool KgslPerfCounter::is_open() const { return fd_ >= 0; }

bool KgslPerfCounter::get(uint32_t group_id, uint32_t countable,
                          uint32_t &offset, uint32_t &offset_hi) {
  if (fd_ < 0)
    return false;

  struct kgsl_perfcounter_get req;
  memset(&req, 0, sizeof(req));
  req.groupid = group_id;
  req.countable = countable;

  if (ioctl(fd_, IOCTL_KGSL_PERFCOUNTER_GET, &req) < 0) {
    error_log("KgslPerfCounter: GET failed (group=%u, countable=%u)", group_id,
              countable);
    return false;
  }

  offset = req.offset;
  offset_hi = req.offset_hi;
  return true;
}

bool KgslPerfCounter::put(uint32_t group_id, uint32_t countable) {
  if (fd_ < 0)
    return false;

  struct kgsl_perfcounter_put req;
  memset(&req, 0, sizeof(req));
  req.groupid = group_id;
  req.countable = countable;

  if (ioctl(fd_, IOCTL_KGSL_PERFCOUNTER_PUT, &req) < 0) {
    error_log("KgslPerfCounter: PUT failed (group=%u, countable=%u)", group_id,
              countable);
    return false;
  }
  return true;
}

bool KgslPerfCounter::read(const std::vector<KgslPerfCounterReq> &requests,
                           std::vector<uint64_t> &values) {
  if (fd_ < 0 || requests.empty())
    return false;

  std::vector<struct kgsl_perfcounter_read_group> groups(requests.size());
  for (size_t i = 0; i < requests.size(); ++i) {
    memset(&groups[i], 0, sizeof(groups[i]));
    groups[i].groupid = requests[i].group_id;
    groups[i].countable = requests[i].countable;
  }

  struct kgsl_perfcounter_read req;
  memset(&req, 0, sizeof(req));
  req.reads = groups.data();
  req.count = static_cast<unsigned int>(groups.size());

  if (ioctl(fd_, IOCTL_KGSL_PERFCOUNTER_READ, &req) < 0) {
    error_log("KgslPerfCounter: READ failed (count=%u)", req.count);
    return false;
  }

  values.resize(groups.size());
  for (size_t i = 0; i < groups.size(); ++i) {
    values[i] = groups[i].value;
  }
  return true;
}

bool KgslPerfCounter::query(uint32_t group_id, uint32_t &max_counters) {
  if (fd_ < 0)
    return false;

  struct kgsl_perfcounter_query req;
  memset(&req, 0, sizeof(req));
  req.groupid = group_id;
  req.countables = nullptr;
  req.count = 0;

  if (ioctl(fd_, IOCTL_KGSL_PERFCOUNTER_QUERY, &req) < 0) {
    error_log("KgslPerfCounter: QUERY failed (group=%u)", group_id);
    return false;
  }

  max_counters = req.max_counters;
  return true;
}
