#include "packet_parser.h"

#include <cstdint>
#include <cstring>

namespace {

const size_t k_header_size = 5;  // 1 type + 4 len
const uint32_t k_max_body_size = 1024 * 1024;  // 1MB

}  // namespace

void packet_parser::add_data(const char* buf, size_t len) {
    buf_.append(buf, len);
}

int packet_parser::get_body_len() const {
    if (buf_.size() < k_header_size)
        return -1;  // 数据不足
    uint32_t len =
        (static_cast<uint32_t>(static_cast<unsigned char>(buf_[1])) << 24) |
        (static_cast<uint32_t>(static_cast<unsigned char>(buf_[2])) << 16) |
        (static_cast<uint32_t>(static_cast<unsigned char>(buf_[3])) << 8) |
        static_cast<uint32_t>(static_cast<unsigned char>(buf_[4]));
    if (len > k_max_body_size)
        return -2;  // 协议错误：body 超长
    return static_cast<int>(len);
}

bool packet_parser::has_complete_pkt() const {
    int body_len = get_body_len();
    return body_len >= 0 && buf_.size() >= k_header_size + static_cast<size_t>(body_len);
}

int packet_parser::get_packet(unsigned char& out_type, std::string& out_body) {
    int body_len = get_body_len();
    if (body_len == -2)
        return -1;  // 协议错误
    if (body_len < 0 || buf_.size() < k_header_size + static_cast<size_t>(body_len))
        return 0;   // 数据不足
    out_type = static_cast<unsigned char>(buf_[0]);
    out_body.assign(buf_.data() + k_header_size, static_cast<size_t>(body_len));
    buf_.erase(0, k_header_size + static_cast<size_t>(body_len));
    return 1;
}
