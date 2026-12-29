#include "h24_cache_engine.h"

#include <algorithm>

namespace h24 {

CacheEngine::CacheEngine(size_t max_entries)
    : max_entries_(std::max<size_t>(1, max_entries)) {}

void CacheEngine::put(const std::string& key,
                      const std::string& value,
                      int64_t now_epoch_sec,
                      int64_t ttl_sec) {
  std::lock_guard<std::mutex> lock(mu_);
  const int64_t expires = ttl_sec > 0 ? (now_epoch_sec + ttl_sec) : 0;

  auto it = index_.find(key);
  if (it != index_.end()) {
    it->second->value = value;
    it->second->expires_at_sec = expires;
    lru_.splice(lru_.begin(), lru_, it->second);
    return;
  }

  if (lru_.size() >= max_entries_) {
    const auto& back = lru_.back();
    index_.erase(back.key);
    lru_.pop_back();
  }

  lru_.push_front(Entry{key, value, expires});
  index_[key] = lru_.begin();
}

std::optional<std::string> CacheEngine::get(const std::string& key, int64_t now_epoch_sec) {
  std::lock_guard<std::mutex> lock(mu_);
  auto it = index_.find(key);
  if (it == index_.end()) return std::nullopt;

  const int64_t exp = it->second->expires_at_sec;
  if (exp > 0 && now_epoch_sec >= exp) {
    lru_.erase(it->second);
    index_.erase(it);
    return std::nullopt;
  }

  lru_.splice(lru_.begin(), lru_, it->second);
  return it->second->value;
}

size_t CacheEngine::evict_expired(int64_t now_epoch_sec) {
  std::lock_guard<std::mutex> lock(mu_);
  size_t removed = 0;
  for (auto it = lru_.begin(); it != lru_.end();) {
    if (it->expires_at_sec > 0 && now_epoch_sec >= it->expires_at_sec) {
      index_.erase(it->key);
      it = lru_.erase(it);
      ++removed;
    } else {
      ++it;
    }
  }
  return removed;
}

size_t CacheEngine::size() const {
  std::lock_guard<std::mutex> lock(mu_);
  return lru_.size();
}

void CacheEngine::clear() {
  std::lock_guard<std::mutex> lock(mu_);
  lru_.clear();
  index_.clear();
}

}  // namespace h24
