#pragma once

#include <cstdint>
#include <string>
#include <string_view>

namespace h24 {

/// On-device extractive AI summarizer for Hindi (Devanagari) and English news articles.
/// Splits into sentences, scores by keyword density, position, and numeric/entity cues,
/// and returns the top `max_sentences` joined cleanly.
std::string ai_summarize(std::string_view plain_text_utf8, int32_t max_sentences = 2);

/// On-device topic classifier returning canonical category id
/// ("india", "world", "sports", "entertainment", "business", "tech", "health", "education").
std::string ai_classify_topic(std::string_view title_utf8, std::string_view body_utf8);

}  // namespace h24
