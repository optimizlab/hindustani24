#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace h24 {

/// Validates that a media URL uses http(s) and is safe for mobile rendering.
bool is_valid_media_url(std::string_view url);

/// Builds a bandwidth-aware image URL (e.g. lower width/quality when data_saver is enabled).
std::string build_responsive_image_url(std::string_view url,
                                       int32_t target_width_px,
                                       bool data_saver);

}  // namespace h24
