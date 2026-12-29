#ifndef NEWSBRAIN_PARAGRAPH_IMAGE_SELECTOR_HPP
#define NEWSBRAIN_PARAGRAPH_IMAGE_SELECTOR_HPP

#include "image_types.hpp"
#include <unordered_set>
#include <vector>

namespace newsbrain::img {

class ParagraphImageSelector {
public:
    // Selects the best non-duplicate approved image for a paragraph from ranked candidates.
    bool selectBest(const std::vector<ScoredCandidate>& rankedCandidates,
                    double minScore,
                    const std::unordered_set<std::string>& usedCanonicalUrls,
                    const std::unordered_set<std::string>& usedStems,
                    ScoredCandidate& outSelected) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_PARAGRAPH_IMAGE_SELECTOR_HPP
