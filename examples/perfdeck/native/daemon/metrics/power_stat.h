#ifndef HAPPY_ANDROID_DAEMON_POWER_STAT_H
#define HAPPY_ANDROID_DAEMON_POWER_STAT_H

#include "base_metric_stat.h"

namespace perfdeck {
class Power;
class Performance;
} // namespace perfdeck

enum class PowerImpl {
  UNAVAILABLE,
  NATIVE_SYS_PATH,
  DEX,
  SHELL_DUMP,
  APP,
};

class PowerStat : public BaseMetricStat {
public:
  PowerStat();
  int update(perfdeck::Power &result);
  void enable() override;
  void disable() override;
  void update(perfdeck::Performance &perf) override;

private:
  void check_available();
  PowerImpl get_impl() const;
  bool update_from_sys_path(perfdeck::Power &result);
  bool update_from_dex(perfdeck::Power &result);
  bool update_from_shell_dump(perfdeck::Power &result);
  bool update_from_app(perfdeck::Power &result);
  static void adjust_value(int &current_ma, int &voltage_mv);
  void data_post_process(perfdeck::Power &result);

  PowerImpl impl_ = PowerImpl::UNAVAILABLE;
  PowerImpl logged_impl_ = PowerImpl::UNAVAILABLE;
  const char *current_path_ = nullptr;
  const char *voltage_path_ = nullptr;
  bool had_check_ = false;
  bool enabled_ = true;
};

#endif // HAPPY_ANDROID_DAEMON_POWER_STAT_H
