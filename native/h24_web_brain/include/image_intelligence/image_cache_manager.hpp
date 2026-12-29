#ifndef NEWSBRAIN_IMAGE_CACHE_MANAGER_HPP
#define NEWSBRAIN_IMAGE_CACHE_MANAGER_HPP

#include "image_config.hpp"
#include "image_types.hpp"
#include <chrono>
#include <mutex>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace newsbrain::img {

class ImageCacheManager {
public:
    std::optional<std::vector<ImageCandidate>> getCandidates(const std::string& key) const;
    void putCandidates(const std::string& key, const std::vector<ImageCandidate>& value);

    std::optional<ArticleContext> getArticleContext(const std::string& key) const;
    void putArticleContext(const std::string& key, const ArticleContext& value);

    void clearAll();

private:
    template <typename T>
    struct Entry {
        T value;
        int64_t expiresAtUnix = 0;
    };

    static int64_t nowUnix();

    mutable std::mutex mutex_;
    std::unordered_map<std::string, Entry<std::vector<ImageCandidate>>> candidateCache_;
    std::unordered_map<std::string, Entry<ArticleContext>> articleCache_;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_CACHE_MANAGER_HPP
