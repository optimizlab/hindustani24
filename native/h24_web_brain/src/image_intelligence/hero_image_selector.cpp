#include "../../include/image_intelligence/hero_image_selector.hpp"

namespace newsbrain::img {

bool HeroImageSelector::selectBest(const std::vector<ScoredCandidate>& rankedCandidates,
                                   double minScore,
                                   ScoredCandidate& outSelected) const {
    for (const auto& sc : rankedCandidates) {
        if (sc.status == VerificationStatus::VERIFIED_APPROVED &&
            sc.relevance.relevanceScore >= minScore) {
            outSelected = sc;
            outSelected.placementRole = "hero";
            return true;
        }
    }
    return false;
}

} // namespace newsbrain::img
