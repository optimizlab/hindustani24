#pragma once

#include <cstddef>
#include <cstdint>
#include <list>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>

namespace h24 {

/// Thread-safe bounded LRU + TTL cache for offline articles and incremental sync deltas.
class CacheEngine {
 public:
  explicit CacheEngine(size_t max_entries = 256);

  void put(const std::string& key,
           const std::string& value,
           int64_t now_epoch_sec,
           int64_t ttl_sec);

  std::optional<std::string> get(const std::string& key, int64_t now_epoch_sec);

  size_t evict_expired(int64_t now_epoch_sec);
  size_t size() const;
  void clear();

 private:
  struct Entry {
    std::string key;
    std::string value;
    int64_t expires_at_sec = 0;
  };

  size_t max_entries_;
  mutable std::mutex mu_;
  std::list<Entry> lru_;
  std::unordered_map<std::string, std::list<Entry>::iterator> index_;
};

}  // namespace h24
