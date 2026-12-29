#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace h24 {

/// Supported Indian and global languages for Hindustani24.
enum class Language : int32_t {
  Unknown = 0,
  Hindi = 1,
  English = 2,
  Bengali = 3,
  Marathi = 4,
  Tamil = 5,
  Telugu = 6,
  Gujarati = 7,
  Kannada = 8,
  Malayalam = 9,
  Punjabi = 10,
};

/// Detects the dominant script/language from a UTF-8 string.
Language detect_language(std::string_view utf8);

/// Normalizes whitespace, removes BOM/zero-width noise, and lowercases ASCII.
std::string normalize_text(std::string_view utf8);

/// Escapes a UTF-8 string for safe inclusion inside a JSON string literal.
std::string json_escape(std::string_view raw);

/// Returns the human-readable ISO code ("hi", "en", etc.) for a Language.
std::string_view language_code(Language lang);

}  // namespace h24
