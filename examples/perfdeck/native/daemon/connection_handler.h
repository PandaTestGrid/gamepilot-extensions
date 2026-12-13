#ifndef HAPPY_ANDROID_DAEMON_CONNECTION_HANDLER_H
#define HAPPY_ANDROID_DAEMON_CONNECTION_HANDLER_H

// 处理单条连接：读 -> 解析 -> 分发，直到断开或协议错误
void handle_client(int client_fd);

#endif
