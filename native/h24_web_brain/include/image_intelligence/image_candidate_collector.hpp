#ifndef NEWSBRAIN_IMAGE_CANDIDATE_COLLECTOR_HPP
#define NEWSBRAIN_IMAGE_CANDIDATE_COLLECTOR_HPP

#include "image_types.hpp"
#include <vector>

namespace newsbrain::img {

class ImageCandidateCollector {
public:
    // Normalizes URLs, removes blacklisted/invalid/duplicate candidates, and applies unrelated-term prefilter.
    std::vector<ImageCandidate> filterAndNormalize(const std::vector<ImageCandidate>& raw,
                                                   const std::string& pageUrl,
                                                   const std::string& contextText) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_CANDIDATE_COLLECTOR_HPP
