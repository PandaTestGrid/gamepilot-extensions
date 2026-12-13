#ifndef HAPPY_ANDROID_DAEMON_APP_CONNECTION_H
#define HAPPY_ANDROID_DAEMON_APP_CONNECTION_H

#include <cstdint>

namespace perfdeck {
class Power;
}

// 单例：仅维护一个 app fd，由 daemon 在 accept 到 app 连接时设置
void set_app_fd(int fd);
void clear_app_fd();
int get_app_fd();

// 向 app 发送 GetPowerReq，阻塞等待 GetPowerRsp（带超时），成功则填入 result 并返回 true
bool send_get_power_req_wait_rsp(perfdeck::Power& result, int timeout_ms);

#endif  // HAPPY_ANDROID_DAEMON_APP_CONNECTION_H
