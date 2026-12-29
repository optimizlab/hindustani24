#include "h24_core.h"

#include <cctype>

namespace h24 {

namespace {

uint32_t next_utf8_codepoint(std::string_view s, size_t& i) {
  const auto c0 = static_cast<unsigned char>(s[i]);
  if (c0 < 0x80) {
    ++i;
    return c0;
  }
  if ((c0 & 0xE0) == 0xC0 && i + 1 < s.size()) {
    uint32_t cp = ((c0 & 0x1F) << 6) | (static_cast<unsigned char>(s[i + 1]) & 0x3F);
    i += 2;
    return cp;
  }
  if ((c0 & 0xF0) == 0xE0 && i + 2 < s.size()) {
    uint32_t cp = ((c0 & 0x0F) << 12) |
                  ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 6) |
                  (static_cast<unsigned char>(s[i + 2]) & 0x3F);
    i += 3;
    return cp;
  }
  if ((c0 & 0xF8) == 0xF0 && i + 3 < s.size()) {
    uint32_t cp = ((c0 & 0x07) << 18) |
                  ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 12) |
                  ((static_cast<unsigned char>(s[i + 2]) & 0x3F) << 6) |
                  (static_cast<unsigned char>(s[i + 3]) & 0x3F);
    i += 4;
    return cp;
  }
  ++i;
  return 0xFFFD;
}

}  // namespace

Language detect_language(std::string_view utf8) {
  size_t devanagari = 0;
  size_t bengali = 0;
  size_t tamil = 0;
  size_t telugu = 0;
  size_t gujarati = 0;
  size_t kannada = 0;
  size_t malayalam = 0;
  size_t gurmukhi = 0;
  size_t latin = 0;

  size_t i = 0;
  while (i < utf8.size()) {
    const uint32_t cp = next_utf8_codepoint(utf8, i);
    if (cp >= 0x0900 && cp <= 0x097F) {
      ++devanagari;
    } else if (cp >= 0x0980 && cp <= 0x09FF) {
      ++bengali;
    } else if (cp >= 0x0A00 && cp <= 0x0A7F) {
      ++gurmukhi;
    } else if (cp >= 0x0A80 && cp <= 0x0AFF) {
      ++gujarati;
    } else if (cp >= 0x0B80 && cp <= 0x0BFF) {
      ++tamil;
    } else if (cp >= 0x0C00 && cp <= 0x0C7F) {
      ++telugu;
    } else if (cp >= 0x0C80 && cp <= 0x0CFF) {
      ++kannada;
    } else if (cp >= 0x0D00 && cp <= 0x0D7F) {
      ++malayalam;
    } else if ((cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z')) {
      ++latin;
    }
  }

  size_t best = 0;
  Language result = Language::Unknown;
  const auto check = [&](size_t count, Language lang) {
    if (count > best) {
      best = count;
      result = lang;
    }
  };
  check(devanagari, Language::Hindi);
  check(latin, Language::English);
  check(bengali, Language::Bengali);
  check(tamil, Language::Tamil);
  check(telugu, Language::Telugu);
  check(gujarati, Language::Gujarati);
  check(kannada, Language::Kannada);
  check(malayalam, Language::Malayalam);
  check(gurmukhi, Language::Punjabi);
  return result;
}

std::string normalize_text(std::string_view utf8) {
  std::string out;
  out.reserve(utf8.size());
  bool prev_space = true;

  for (size_t i = 0; i < utf8.size();) {
    const auto c0 = static_cast<unsigned char>(utf8[i]);
    // Skip UTF-8 BOM (EF BB BF)
    if (c0 == 0xEF && i + 2 < utf8.size() &&
        static_cast<unsigned char>(utf8[i + 1]) == 0xBB &&
        static_cast<unsigned char>(utf8[i + 2]) == 0xBF) {
      i += 3;
      continue;
    }
    if (c0 < 0x80) {
      if (std::isspace(c0)) {
        if (!prev_space) {
          out.push_back(' ');
          prev_space = true;
        }
      } else {
        out.push_back(static_cast<char>(std::tolower(c0)));
        prev_space = false;
      }
      ++i;
    } else {
      out.push_back(utf8[i]);
      prev_space = false;
      ++i;
    }
  }

  if (!out.empty() && out.back() == ' ') {
    out.pop_back();
  }
  return out;
}

std::string json_escape(std::string_view raw) {
  std::string out;
  out.reserve(raw.size() + 8);
  for (unsigned char c : raw) {
    switch (c) {
      case '"': out += "\\\""; break;
      case '\\': out += "\\\\"; break;
      case '\b': out += "\\b"; break;
      case '\f': out += "\\f"; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default:
        if (c < 0x20) {
          char buf[7];
          std::snprintf(buf, sizeof(buf), "\\u%04x", c);
          out += buf;
        } else {
          out.push_back(static_cast<char>(c));
        }
        break;
    }
  }
  return out;
}

std::string_view language_code(Language lang) {
  switch (lang) {
    case Language::Hindi: return "hi";
    case Language::English: return "en";
    case Language::Bengali: return "bn";
    case Language::Marathi: return "mr";
    case Language::Tamil: return "ta";
    case Language::Telugu: return "te";
    case Language::Gujarati: return "gu";
    case Language::Kannada: return "kn";
    case Language::Malayalam: return "ml";
    case Language::Punjabi: return "pa";
    default: return "und";
  }
}

}  // namespace h24
