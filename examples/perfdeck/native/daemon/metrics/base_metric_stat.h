#ifndef HAPPY_ANDROID_DAEMON_BASE_METRIC_STAT_H
#define HAPPY_ANDROID_DAEMON_BASE_METRIC_STAT_H

namespace perfdeck {
class Performance;
}

// 指标采集基类：各指标统一实现 enable/disable/update
class BaseMetricStat {
 public:
  virtual ~BaseMetricStat() = default;
  virtual void enable() = 0;
  virtual void disable() = 0;
  virtual void update(perfdeck::Performance& perf) = 0;
};

#endif  // HAPPY_ANDROID_DAEMON_BASE_METRIC_STAT_H
