#pragma once

#include "h24_core.h"

#include <cstdint>
#include <string>
#include <string_view>

namespace h24 {

/// Strips HTML/script/style tags and decodes common HTML entities to plain UTF-8 text.
std::string strip_html(std::string_view html);

/// Estimates reading time in minutes (min 1) tuned for Hindi Devanagari and English.
int32_t estimate_reading_minutes(std::string_view plain_text, Language lang);

}  // namespace h24
