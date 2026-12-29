#include "h24_media_engine.h"

#include <algorithm>

namespace h24 {

bool is_valid_media_url(std::string_view url) {
  if (url.size() < 10 || url.size() > 2048) return false;
  return url.rfind("https://", 0) == 0 || url.rfind("http://", 0) == 0;
}

std::string build_responsive_image_url(std::string_view url,
                                       int32_t target_width_px,
                                       bool data_saver) {
  if (!is_valid_media_url(url)) return {};
  const int32_t clamped_w = std::clamp(data_saver ? target_width_px / 2 : target_width_px, 160, 1200);
  const int32_t quality = data_saver ? 55 : 78;

  std::string out(url);
  // Append standard CDN resize parameters if Unsplash or generic query-friendly CDN
  if (out.find('?') == std::string::npos) {
    out += "?";
  } else if (out.back() != '&' && out.back() != '?') {
    out += "&";
  }
  out += "w=" + std::to_string(clamped_w) + "&q=" + std::to_string(quality);
  return out;
}

}  // namespace h24
