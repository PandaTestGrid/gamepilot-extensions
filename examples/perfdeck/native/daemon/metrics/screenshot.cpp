#include "screenshot.h"

#include "log.h"
#include "protobuf/PerfDeckMessage.pb.h"

#include <array>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <mutex>
#include <vector>

#include <sys/wait.h>

namespace {

std::mutex g_screencap_mutex;

constexpr size_t k_max_screencap_bytes = 48U * 1024U * 1024U;

uint32_t read_le32(const uint8_t *p) {
  return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
         (static_cast<uint32_t>(p[2]) << 16) |
         (static_cast<uint32_t>(p[3]) << 24);
}

// screencap 头里第三项为 PixelFormat / HAL 整型（与
// frameworks/native/libs/ui/include/ui/PixelFormat.h、 system/graphics HAL
// 定义一致）。负数为 SurfaceFlinger 逻辑格式，一般不会出现于截屏缓冲。
// 仅支持「每行等宽 packed」布局；YUV/多平面等返回 0，validate 失败。
unsigned bytes_per_pixel(int32_t android_format) {
  switch (android_format) {
  case -4: // PIXEL_FORMAT_CUSTOM
  case -3: // PIXEL_FORMAT_TRANSLUCENT
  case -2: // PIXEL_FORMAT_TRANSPARENT
  case -1: // PIXEL_FORMAT_OPAQUE
  case 0:  // PIXEL_FORMAT_UNKNOWN / NONE
    return 0U;
  case 1:  // HAL_PIXEL_FORMAT_RGBA_8888
  case 2:  // HAL_PIXEL_FORMAT_RGBX_8888
  case 5:  // HAL_PIXEL_FORMAT_BGRA_8888
  case 8:  // HAL_PIXEL_FORMAT_BGRX_8888
  case 43: // HAL_PIXEL_FORMAT_RGBA_1010102
    return 4U;
  case 3: // HAL_PIXEL_FORMAT_RGB_888
    return 3U;
  case 4: // HAL_PIXEL_FORMAT_RGB_565
  case 6: // HAL_PIXEL_FORMAT_RGBA_5551
  case 7: // HAL_PIXEL_FORMAT_RGBA_4444
    return 2U;
  case 22: // HAL_PIXEL_FORMAT_RGBA_FP16
    return 8U;
  case static_cast<int32_t>(
      0x38): // HAL / PIXEL_FORMAT_R_8（Lineage ui/PixelFormat.h）
    return 1U;
  default:
    return 0U;
  }
}

perfdeck::ScreenShotFormat android_format_to_proto(int32_t f) {
  switch (f) {
  case -4:
    return perfdeck::SCREENSHOT_FORMAT_CUSTOM;
  case -3:
    return perfdeck::SCREENSHOT_FORMAT_TRANSLUCENT;
  case -2:
    return perfdeck::SCREENSHOT_FORMAT_TRANSPARENT;
  case -1:
    return perfdeck::SCREENSHOT_FORMAT_OPAQUE;
  case 0:
    return perfdeck::SCREENSHOT_FORMAT_UNKNOWN;
  case 1:
    return perfdeck::SCREENSHOT_FORMAT_RGBA_8888;
  case 2:
    return perfdeck::SCREENSHOT_FORMAT_RGBX_8888;
  case 3:
    return perfdeck::SCREENSHOT_FORMAT_RGB_888;
  case 4:
    return perfdeck::SCREENSHOT_FORMAT_RGB_565;
  case 5:
    return perfdeck::SCREENSHOT_FORMAT_BGRA_8888;
  case 6:
    return perfdeck::SCREENSHOT_FORMAT_RGBA_5551;
  case 7:
    return perfdeck::SCREENSHOT_FORMAT_RGBA_4444;
  case 8:
    return perfdeck::SCREENSHOT_FORMAT_BGRX_8888;
  case 22:
    return perfdeck::SCREENSHOT_FORMAT_RGBA_FP16;
  case 43:
    return perfdeck::SCREENSHOT_FORMAT_RGBA_1010102;
  case static_cast<int32_t>(0x38):
    return perfdeck::SCREENSHOT_FORMAT_R_8;
  default:
    return perfdeck::SCREENSHOT_FORMAT_UNKNOWN;
  }
}

bool read_pipe_all(FILE *fp, std::vector<uint8_t> *out) {
  out->clear();
  std::array<char, 65536> buf{};
  while (true) {
    const size_t n = fread(buf.data(), 1, buf.size(), fp);
    if (n > 0) {
      if (out->size() + n > k_max_screencap_bytes) {
        return false;
      }
      out->insert(out->end(), buf.data(), buf.data() + n);
    }
    if (n < buf.size()) {
      break;
    }
  }
  return ferror(fp) == 0;
}

bool run_screencap_raw(std::vector<uint8_t> *out) {
  std::lock_guard<std::mutex> lock(g_screencap_mutex);
  const char *cmd = "/system/bin/screencap";
  errno = 0;
  FILE *fp = popen(cmd, "r");
  if (fp == nullptr) {
    error_log("screencap popen failed: %s", strerror(errno));
    return false;
  }
  const bool ok_read = read_pipe_all(fp, out);
  const int st = pclose(fp);
  if (!ok_read) {
    error_log("screencap read failed");
    return false;
  }
  if (!WIFEXITED(st) || WEXITSTATUS(st) != 0) {
    error_log("screencap exit status=%d bytes=%zu", st, out->size());
    return false;
  }
  if (out->empty()) {
    error_log("screencap produced empty output");
    return false;
  }
  return true;
}

bool validate_payload(size_t payload_len, uint32_t w, uint32_t h,
                      int32_t android_format, size_t *row_bytes_out) {
  if (w == 0 || h == 0 || w > 8192 || h > 8192) {
    return false;
  }
  const unsigned bpp = bytes_per_pixel(android_format);
  if (bpp == 0 || payload_len == 0) {
    return false;
  }
  if (payload_len % h != 0) {
    return false;
  }
  const size_t row_bytes = payload_len / h;
  if (row_bytes % bpp != 0) {
    return false;
  }
  if (row_bytes < static_cast<size_t>(w) * bpp) {
    return false;
  }
  *row_bytes_out = row_bytes;
  return true;
}

// 供 Client 将 raw 编码为 PNG：screenshot
// 为去头后的像素区；width/height/stride/format； bpp 为每像素位数（8 *
// bytes_per_pixel），便于与 proto ScreenShotFormat 一起使用。
bool fill_from_raw(const std::vector<uint8_t> &data,
                   perfdeck::ScreenShot *out) {
  if (out == nullptr || data.size() < 12) {
    return false;
  }
  const uint8_t *p = data.data();
  const uint32_t w = read_le32(p);
  const uint32_t h = read_le32(p + 4);
  const int32_t f = static_cast<int32_t>(read_le32(p + 8));

  size_t hdr = 12;
  size_t row_bytes = 0;
  if (data.size() >= 16 &&
      validate_payload(data.size() - 16, w, h, f, &row_bytes)) {
    hdr = 16;
  } else if (!validate_payload(data.size() - 12, w, h, f, &row_bytes)) {
    return false;
  }

  const unsigned bpp = bytes_per_pixel(f);
  out->Clear();
  out->set_width(w);
  out->set_height(h);
  out->set_stride(static_cast<uint32_t>(row_bytes));
  out->set_format(android_format_to_proto(f));
  if (bpp > 0) {
    out->set_bpp(static_cast<uint32_t>(bpp * 8U));
  }
  out->set_screenshot(reinterpret_cast<const char *>(p + hdr),
                      data.size() - hdr);
  return true;
}

bool capture_with_screencap(perfdeck::ScreenShot *out) {
  if (out == nullptr) {
    return false;
  }
  std::vector<uint8_t> raw;
  if (!run_screencap_raw(&raw) || !fill_from_raw(raw, out)) {
    return false;
  }
  debug_log("screencap raw ok: %u x %u stride_bytes=%u format=%d bpp=%u",
            out->width(), out->height(), out->stride(),
            static_cast<int>(out->format()), out->bpp());
  return true;
}

} // namespace

Screenshot::Screenshot() = default;

Screenshot::~Screenshot() = default;

void Screenshot::enable() {
  enabled_ = true;
  reset();
}

void Screenshot::disable() {
  enabled_ = false;
  reset();
}

void Screenshot::reset() { capture_delta_ = 0; }

void Screenshot::set_capture_interval(uint32_t interval) {
  if (interval < 1U) {
    interval = 1U;
  }
  capture_interval_ = interval;
  capture_delta_ = 0;
}

void Screenshot::update(perfdeck::Performance &perf) {
  if (!enabled_) {
    debug_log("Screenshot update skipped: disabled");
    return;
  }

  ++capture_delta_;
  if (capture_delta_ < capture_interval_) {
    debug_log("Screenshot update skipped: capture_delta=%u capture_interval=%u",
              capture_delta_, capture_interval_);
    return;
  }
  capture_delta_ = 0;

  if (!capture_with_screencap(perf.mutable_screenshot())) {
    perf.clear_screenshot();
    error_log("capture screenshot (screencap) failed");
  } else {
    debug_log("capture screenshot finished");
  }
}
