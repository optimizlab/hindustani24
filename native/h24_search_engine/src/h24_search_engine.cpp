#include "h24_search_engine.h"
#include "h24_core.h"

#include <sstream>
#include <string>
#include <vector>

namespace h24 {

namespace {

std::vector<std::string> split_tokens(const std::string& normalized) {
  std::vector<std::string> tokens;
  std::istringstream iss(normalized);
  std::string tok;
  while (iss >> tok) {
    if (!tok.empty()) {
      tokens.push_back(std::move(tok));
    }
  }
  return tokens;
}

}  // namespace

double score_query_match(std::string_view query_utf8,
                         std::string_view title_utf8,
                         std::string_view body_utf8,
                         std::string_view tags_utf8) {
  const std::string q_norm = normalize_text(query_utf8);
  if (q_norm.empty()) return 0.0;

  const auto tokens = split_tokens(q_norm);
  if (tokens.empty()) return 0.0;

  const std::string t_norm = normalize_text(title_utf8);
  const std::string b_norm = normalize_text(body_utf8);
  const std::string g_norm = normalize_text(tags_utf8);

  double score = 0.0;
  // Exact phrase bonus in title
  if (t_norm.find(q_norm) != std::string::npos) {
    score += 5.0;
  }

  for (const auto& tok : tokens) {
    if (t_norm.find(tok) != std::string::npos) score += 3.0;
    if (g_norm.find(tok) != std::string::npos) score += 2.0;
    if (b_norm.find(tok) != std::string::npos) score += 1.0;
  }
  return score;
}

}  // namespace h24
