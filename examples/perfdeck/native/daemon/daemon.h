#ifndef HAPPY_ANDROID_DAEMON_DAEMON_H
#define HAPPY_ANDROID_DAEMON_DAEMON_H

enum message_type : unsigned char {
  msg_start_test_req = 1,
  msg_start_test_rsp = 2,
  msg_stop_test_req = 3,
  msg_stop_test_rsp = 4,
  msg_performance = 5,
  msg_get_power_req = 6,
  msg_get_power_rsp = 7,
  msg_get_gpu_counter_info_req = 8,
  msg_get_gpu_counter_info_rsp = 9,
  msg_enable_metric_req = 10,
  msg_enable_gpu_metric_req = 12,
  msg_daemon_log_ntf = 13,
  msg_version_check_req = 14,
  msg_version_check_rsp = 15,
  msg_set_screenshot_interval_req = 16,
  msg_set_power_interval_req = 17,
};

// 返回 0 正常，非 0 表示错误退出
int run();

#endif
