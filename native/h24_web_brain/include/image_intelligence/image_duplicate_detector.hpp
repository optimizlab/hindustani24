#ifndef NEWSBRAIN_IMAGE_DUPLICATE_DETECTOR_HPP
#define NEWSBRAIN_IMAGE_DUPLICATE_DETECTOR_HPP

#include "image_types.hpp"
#include <string>
#include <unordered_set>
#include <vector>

namespace newsbrain::img {

class ImageDuplicateDetector {
public:
    std::vector<ImageCandidate> deduplicate(const std::vector<ImageCandidate>& candidates) const;

    DuplicateCheckResult checkAgainst(const ImageCandidate& candidate,
                                      const std::unordered_set<std::string>& usedCanonicalUrls,
                                      const std::unordered_set<std::string>& usedStems) const;

    std::string extractFilenameStem(const std::string& url) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_DUPLICATE_DETECTOR_HPP
