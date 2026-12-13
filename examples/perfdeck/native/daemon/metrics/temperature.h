#ifndef HAPPY_ANDROID_DAEMON_TEMPERATURE_H
#define HAPPY_ANDROID_DAEMON_TEMPERATURE_H

#include "base_metric_stat.h"

namespace perfdeck {
class Performance;
}

class TemperatureStat : public BaseMetricStat {
public:
  enum TempType : int {
    TYPE_CPU = 0,
    TYPE_GPU = 1,
    TYPE_BATTERY = 2,
    TYPE_MAX = 3,
  };

  TemperatureStat();
  ~TemperatureStat() override;

  void enable() override;
  void disable() override;
  void update(perfdeck::Performance &perf) override;

private:
  static void check_available();
  static bool get_temperature(TempType type, int &temp_celsius);
  bool enabled_ = false;
  int cpu_temp_c_ = 0;
  int gpu_temp_c_ = 0;
  int battery_temp_c_ = 0;
};

#endif // HAPPY_ANDROID_DAEMON_TEMPERATURE_H
