#ifndef HAPPY_ANDROID_DAEMON_PACKET_PARSER_H
#define HAPPY_ANDROID_DAEMON_PACKET_PARSER_H

#include <cstddef>
#include <cstdint>
#include <string>

// 线缆格式：1 字节 type + 4 字节长度(大端) + body
// 累积数据，按帧解析
class packet_parser {
public:
    void add_data(const char* buf, size_t len);

    // 返回 1=取到一帧(type/body 已填)，0=数据不足，-1=协议错误
    int get_packet(unsigned char& out_type, std::string& out_body);

private:
    bool has_complete_pkt() const;
    // 解析头 5 字节中的 body 长度，无效或超限返回 -1
    int get_body_len() const;

    std::string buf_;
};

#endif
