#pragma once

#include <string_view>

namespace h24 {

/// Scores a bilingual (Hindi/English) query against title, body, and tags.
/// Returns a relevance score >= 0.0 (0.0 means no match).
double score_query_match(std::string_view query_utf8,
                         std::string_view title_utf8,
                         std::string_view body_utf8,
                         std::string_view tags_utf8);

}  // namespace h24
