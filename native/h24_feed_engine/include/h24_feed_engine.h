#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace h24 {

/// Lightweight feed item descriptor for ranking & deduplication.
struct FeedItem {
  std::string id;
  std::string category;
  int64_t published_epoch_sec = 0;
  bool is_breaking = false;
  bool is_sponsored = false;
  double topic_affinity = 0.0;  // 0.0 .. 1.0
  double computed_score = 0.0;
};

/// Deduplicates items by `id`, computes editorial ranking score, and sorts descending.
void rank_and_dedupe(std::vector<FeedItem>& items, int64_t now_epoch_sec);

}  // namespace h24
