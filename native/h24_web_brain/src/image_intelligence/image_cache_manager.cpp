#include "../../include/image_intelligence/image_cache_manager.hpp"

namespace newsbrain::img {

int64_t ImageCacheManager::nowUnix() {
    auto now = std::chrono::system_clock::now().time_since_epoch();
    return std::chrono::duration_cast<std::chrono::seconds>(now).count();
}

std::optional<std::vector<ImageCandidate>> ImageCacheManager::getCandidates(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = candidateCache_.find(key);
    if (it == candidateCache_.end()) return std::nullopt;
    if (it->second.expiresAtUnix < nowUnix()) return std::nullopt;
    return it->second.value;
}

void ImageCacheManager::putCandidates(const std::string& key, const std::vector<ImageCandidate>& value) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (candidateCache_.size() >= CacheSettings::maxCandidateCache) {
        candidateCache_.erase(candidateCache_.begin());
    }
    candidateCache_[key] = Entry<std::vector<ImageCandidate>>{value, nowUnix() + CacheSettings::cacheTtlSeconds};
}

std::optional<ArticleContext> ImageCacheManager::getArticleContext(const std::string& key) const {
    std::lock_guard<std::mutex> lock(mutex_);
    auto it = articleCache_.find(key);
    if (it == articleCache_.end()) return std::nullopt;
    if (it->second.expiresAtUnix < nowUnix()) return std::nullopt;
    return it->second.value;
}

void ImageCacheManager::putArticleContext(const std::string& key, const ArticleContext& value) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (articleCache_.size() >= CacheSettings::maxArticleContextCache) {
        articleCache_.erase(articleCache_.begin());
    }
    articleCache_[key] = Entry<ArticleContext>{value, nowUnix() + CacheSettings::cacheTtlSeconds};
}

void ImageCacheManager::clearAll() {
    std::lock_guard<std::mutex> lock(mutex_);
    candidateCache_.clear();
    articleCache_.clear();
}

} // namespace newsbrain::img
