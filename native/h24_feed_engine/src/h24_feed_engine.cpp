#include "h24_feed_engine.h"

#include <algorithm>
#include <cmath>
#include <unordered_set>

namespace h24 {

void rank_and_dedupe(std::vector<FeedItem>& items, int64_t now_epoch_sec) {
  std::unordered_set<std::string> seen;
  seen.reserve(items.size());

  std::vector<FeedItem> unique;
  unique.reserve(items.size());

  for (auto& item : items) {
    if (item.id.empty() || !seen.insert(item.id).second) {
      continue;
    }
    const double age_hours =
        std::max(0.0, static_cast<double>(now_epoch_sec - item.published_epoch_sec) / 3600.0);
    const double recency_score = 100.0 / (1.0 + age_hours * 0.15);
    const double breaking_bonus = item.is_breaking ? 45.0 : 0.0;
    const double affinity_bonus = std::clamp(item.topic_affinity, 0.0, 1.0) * 25.0;
    const double sponsored_adjust = item.is_sponsored ? -10.0 : 0.0;

    item.computed_score = recency_score + breaking_bonus + affinity_bonus + sponsored_adjust;
    unique.push_back(std::move(item));
  }

  std::sort(unique.begin(), unique.end(), [](const FeedItem& a, const FeedItem& b) {
    if (a.computed_score != b.computed_score) {
      return a.computed_score > b.computed_score;
    }
    return a.published_epoch_sec > b.published_epoch_sec;
  });

  items = std::move(unique);
}

}  // namespace h24
