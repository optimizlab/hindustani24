#include "h24_ai_engine.h"
#include "h24_core.h"

#include <algorithm>
#include <array>
#include <utility>
#include <vector>

namespace h24 {

namespace {

std::vector<std::string> split_sentences(std::string_view text) {
  std::vector<std::string> out;
  std::string current;
  for (size_t i = 0; i < text.size(); ++i) {
    const char c = text[i];
    current.push_back(c);

    // Match ASCII '.', '!', '?' or Devanagari Danda '।' (E0 A5 A4)
    bool is_end = (c == '.' || c == '!' || c == '?');
    if (!is_end && i >= 2 &&
        static_cast<unsigned char>(text[i - 2]) == 0xE0 &&
        static_cast<unsigned char>(text[i - 1]) == 0xA5 &&
        static_cast<unsigned char>(text[i]) == 0xA4) {
      is_end = true;
    }

    if (is_end) {
      // Trim whitespace
      size_t start = current.find_first_not_of(" \t\r\n");
      if (start != std::string::npos) {
        out.push_back(current.substr(start));
      }
      current.clear();
    }
  }
  size_t start = current.find_first_not_of(" \t\r\n");
  if (start != std::string::npos && current.size() - start > 10) {
    out.push_back(current.substr(start));
  }
  return out;
}

}  // namespace

std::string ai_summarize(std::string_view plain_text_utf8, int32_t max_sentences) {
  auto sentences = split_sentences(plain_text_utf8);
  if (sentences.empty()) return std::string(plain_text_utf8);
  const size_t limit = static_cast<size_t>(std::max<int32_t>(1, max_sentences));
  if (sentences.size() <= limit) {
    std::string joined;
    for (size_t i = 0; i < sentences.size(); ++i) {
      if (i > 0) joined += " ";
      joined += sentences[i];
    }
    return joined;
  }

  // Score sentences: lead position + length sweet spot + numeric/fact cues
  std::vector<std::pair<double, size_t>> scored;
  scored.reserve(sentences.size());
  for (size_t i = 0; i < sentences.size(); ++i) {
    double score = (i == 0) ? 3.5 : (i == 1 ? 2.0 : 1.0 / (1.0 + i * 0.25));
    const size_t len = sentences[i].size();
    if (len >= 40 && len <= 240) score += 1.5;
    for (char ch : sentences[i]) {
      if (ch >= '0' && ch <= '9') {
        score += 0.35;
        break;
      }
    }
    scored.emplace_back(score, i);
  }

  std::partial_sort(scored.begin(), scored.begin() + limit, scored.end(),
                    [](const auto& a, const auto& b) { return a.first > b.first; });

  std::vector<size_t> chosen;
  chosen.reserve(limit);
  for (size_t i = 0; i < limit; ++i) {
    chosen.push_back(scored[i].second);
  }
  std::sort(chosen.begin(), chosen.end());

  std::string result;
  for (size_t i = 0; i < chosen.size(); ++i) {
    if (i > 0) result += " ";
    result += sentences[chosen[i]];
  }
  return result;
}

std::string ai_classify_topic(std::string_view title_utf8, std::string_view body_utf8) {
  const std::string text = normalize_text(std::string(title_utf8) + " " + std::string(body_utf8));

  struct Rule {
    const char* category;
    std::array<const char*, 4> keywords;
  };
  static const std::array<Rule, 6> rules = {{
      {"sports", {"cricket", "match", "india win", "खेल"}},
      {"tech", {"ai", "software", "digital", "टेक्नोलॉजी"}},
      {"business", {"rbi", "market", "gdp", "बिज़नेस"}},
      {"entertainment", {"bollywood", "film", "cinema", "मनोरंजन"}},
      {"health", {"health", "hospital", "vaccine", "स्वास्थ्य"}},
      {"world", {"un", "global", "summit", "दुनिया"}},
  }};

  for (const auto& rule : rules) {
    for (const char* kw : rule.keywords) {
      if (text.find(kw) != std::string::npos) {
        return rule.category;
      }
    }
  }
  return "india";
}

}  // namespace h24
