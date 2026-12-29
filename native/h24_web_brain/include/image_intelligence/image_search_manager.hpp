#ifndef NEWSBRAIN_IMAGE_SEARCH_MANAGER_HPP
#define NEWSBRAIN_IMAGE_SEARCH_MANAGER_HPP

#include "image_config.hpp"
#include "image_types.hpp"
#include <string>
#include <vector>

namespace newsbrain::img {

class ImageSearchManager {
public:
    explicit ImageSearchManager(const SearchProviderConfig& config = {});

    std::vector<ImageCandidate> extractEmbeddedImages(const std::string& html,
                                                      const std::string& pageUrl) const;

    std::vector<ImageCandidate> extractSourceMetaImages(const std::string& html,
                                                        const std::string& pageUrl) const;

    std::vector<ImageCandidate> fetchSourceMetaFromUrl(const std::string& pageUrl) const;

    // Orchestrates multi-provider search (Wikimedia Commons, Wikipedia, Bing, DuckDuckGo, Google)
    std::vector<ImageCandidate> searchAllProviders(const std::string& query,
                                                   int maxImages = RetrievalLimits::maxCandidatesPerParagraph) const;

    std::vector<ImageCandidate> searchWikimediaCommons(const std::string& query, int maxImages) const;
    std::vector<ImageCandidate> searchWikipedia(const std::string& query, int maxImages) const;
    std::vector<ImageCandidate> searchBing(const std::string& query, int maxImages) const;
    std::vector<ImageCandidate> searchDuckDuckGo(const std::string& query, int maxImages) const;
    std::vector<ImageCandidate> searchGoogle(const std::string& query, int maxImages) const;

private:
    SearchProviderConfig config_;
    std::string httpGet(const std::string& url) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_SEARCH_MANAGER_HPP
