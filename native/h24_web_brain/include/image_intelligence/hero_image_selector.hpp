#ifndef NEWSBRAIN_HERO_IMAGE_SELECTOR_HPP
#define NEWSBRAIN_HERO_IMAGE_SELECTOR_HPP

#include "image_types.hpp"
#include "image_config.hpp"
#include <vector>

namespace newsbrain::img {

class HeroImageSelector {
public:
    // Selects the single best approved hero image from already scored/ranked candidates.
    bool selectBest(const std::vector<ScoredCandidate>& rankedCandidates,
                    double minScore,
                    ScoredCandidate& outSelected) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_HERO_IMAGE_SELECTOR_HPP
