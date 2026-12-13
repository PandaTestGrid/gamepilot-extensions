#ifndef HAPPY_ANDROID_DAEMON_KGSL_PERF_COUNTER_H
#define HAPPY_ANDROID_DAEMON_KGSL_PERF_COUNTER_H

#include <cstdint>
#include <vector>

struct KgslPerfCounterReq {
  uint32_t group_id;
  uint32_t countable;
};

class KgslPerfCounter {
public:
  KgslPerfCounter();
  ~KgslPerfCounter();

  KgslPerfCounter(const KgslPerfCounter &) = delete;
  KgslPerfCounter &operator=(const KgslPerfCounter &) = delete;

  bool open();
  void close();
  bool is_open() const;

  // 申请一个性能计数器，返回 offset（寄存器偏移），失败返回 false
  bool get(uint32_t group_id, uint32_t countable, uint32_t &offset,
           uint32_t &offset_hi);

  // 释放一个已申请的性能计数器
  bool put(uint32_t group_id, uint32_t countable);

  // 批量读取性能计数器的值
  bool read(const std::vector<KgslPerfCounterReq> &requests,
            std::vector<uint64_t> &values);

  // 查询某个 group 的最大可用计数器数
  bool query(uint32_t group_id, uint32_t &max_counters);

private:
  static constexpr const char *kDevicePath = "/dev/kgsl-3d0";
  static constexpr const char *kPerfcounterPath =
      "/sys/class/kgsl/kgsl-3d0/perfcounter";
  int fd_ = -1;
};

#endif // HAPPY_ANDROID_DAEMON_KGSL_PERF_COUNTER_H
