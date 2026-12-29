#include "h24_content_engine.h"

#include <algorithm>
#include <cctype>
#include <string_view>

namespace h24 {

namespace {

void replace_all(std::string& s, std::string_view from, std::string_view to) {
  size_t pos = 0;
  while ((pos = s.find(from, pos)) != std::string::npos) {
    s.replace(pos, from.size(), to);
    pos += to.size();
  }
}

std::string decode_html_entities(std::string text) {
  static const struct {
    const char* name;
    const char* utf8;
  } kNamed[] = {
      {"quot", "\""}, {"apos", "'"}, {"lt", "<"},   {"gt", ">"},   {"amp", "&"},
      {"nbsp", " "},  {"thinsp", "\xE2\x80\x89"}, {"ensp", "\xE2\x80\x82"},
      {"emsp", "\xE2\x80\x83"}, {"mdash", "\xE2\x80\x94"}, {"ndash", "\xE2\x80\x93"},
      {"hellip", "\xE2\x80\xA6"}, {"bull", "\xE2\x80\xA2"}, {"lsquo", "\xE2\x80\x98"},
      {"rsquo", "\xE2\x80\x99"}, {"ldquo", "\xE2\x80\x9C"}, {"rdquo", "\xE2\x80\x9D"},
      {"laquo", "\xC0\xAB"},     {"raquo", "\xC0\xBB"},   {"lsaquo", "\xE2\x80\xB9"},
      {"rsaquo", "\xE2\x80\xBA"}, {"copy", "\xC2\xA9"},   {"reg", "\xC2\xAE"},
      {"trade", "\xE2\x84\xA2"}, {"euro", "\xE2\x82\xAC"}, {"pound", "\xC2\xA3"},
      {"yen", "\xC2\xA5"},       {"deg", "\xC2\xB0"},     {"middot", "\xC2\xB7"},
      {"times", "\xC3\x97"},     {"divide", "\xC3\xB7"}};

  auto append_utf8 = [](std::string& out, int code) {
    if (code < 0x80) {
      out += static_cast<char>(code);
    } else if (code < 0x800) {
      out += static_cast<char>(0xC0 | (code >> 6));
      out += static_cast<char>(0x80 | (code & 0x3F));
    } else if (code < 0x10000) {
      out += static_cast<char>(0xE0 | (code >> 12));
      out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
      out += static_cast<char>(0x80 | (code & 0x3F));
    } else {
      out += static_cast<char>(0xF0 | (code >> 18));
      out += static_cast<char>(0x80 | ((code >> 12) & 0x3F));
      out += static_cast<char>(0x80 | ((code >> 6) & 0x3F));
      out += static_cast<char>(0x80 | (code & 0x3F));
    }
  };

  for (int pass = 0; pass < 2; ++pass) {
    std::string next;
    next.reserve(text.size());
    size_t i = 0;
    bool changed = false;
    while (i < text.size()) {
      if (text[i] == '&') {
        size_t semi = text.find(';', i);
        if (semi != std::string::npos && semi - i > 1 && semi - i < 10) {
          std::string entity = text.substr(i + 1, semi - i - 1);
          bool found = false;
          if (entity.size() > 1 && entity[0] == '#') {
            bool hex = entity[1] == 'x' || entity[1] == 'X';
            std::string num_str = hex ? entity.substr(2) : entity.substr(1);
            if (!num_str.empty()) {
              int code = 0;
              try {
                code = std::stoi(num_str, nullptr, hex ? 16 : 10);
              } catch (...) {
              }
              if (code > 0 && code <= 0x10FFFF &&
                  (code < 0xD800 || code > 0xDFFF)) {
                append_utf8(next, code);
                found = true;
              }
            }
          } else {
            for (const auto& e : kNamed) {
              if (entity == e.name) {
                next += e.utf8;
                found = true;
                break;
              }
            }
          }
          if (found) {
            changed = true;
            i = semi + 1;
            continue;
          }
        }
      }
      next += text[i++];
    }
    text = next;
    if (!changed || text.find('&') == std::string::npos) break;
  }
  return text;
}

}  // namespace

std::string strip_html(std::string_view html) {
  std::string out;
  out.reserve(html.size());

  bool in_tag = false;
  bool last_space = true;

  for (size_t i = 0; i < html.size(); ++i) {
    const char c = html[i];
    if (c == '<') {
      in_tag = true;
      continue;
    }
    if (c == '>') {
      in_tag = false;
      if (!last_space) {
        out.push_back(' ');
        last_space = true;
      }
      continue;
    }
    if (in_tag) continue;

    if (std::isspace(static_cast<unsigned char>(c))) {
      if (!last_space) {
        out.push_back(' ');
        last_space = true;
      }
    } else {
      out.push_back(c);
      last_space = false;
    }
  }

  out = decode_html_entities(out);

  if (!out.empty() && out.back() == ' ') {
    out.pop_back();
  }
  return out;
}

int32_t estimate_reading_minutes(std::string_view plain_text, Language lang) {
  size_t words = 0;
  bool in_word = false;
  for (unsigned char c : plain_text) {
    if (std::isspace(c)) {
      in_word = false;
    } else if (!in_word) {
      in_word = true;
      ++words;
    }
  }
  const int32_t wpm = (lang == Language::Hindi || lang == Language::Marathi) ? 180 : 220;
  return std::max<int32_t>(1, static_cast<int32_t>((words + wpm - 1) / wpm));
}

}  // namespace h24
