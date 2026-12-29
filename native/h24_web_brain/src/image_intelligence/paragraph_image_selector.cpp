#include "../../include/image_intelligence/paragraph_image_selector.hpp"
#include "../../include/image_intelligence/image_duplicate_detector.hpp"

namespace newsbrain::img {

bool ParagraphImageSelector::selectBest(
    const std::vector<ScoredCandidate>& rankedCandidates,
    double minScore,
    const std::unordered_set<std::string>& usedCanonicalUrls,
    const std::unordered_set<std::string>& usedStems,
    ScoredCandidate& outSelected) const {
    ImageDuplicateDetector dup;
    for (const auto& sc : rankedCandidates) {
        if (sc.status != VerificationStatus::VERIFIED_APPROVED) continue;
        if (sc.relevance.relevanceScore < minScore) continue;
        if (dup.checkAgainst(sc.candidate, usedCanonicalUrls, usedStems).isDuplicate) continue;
        outSelected = sc;
        outSelected.placementRole = "inline";
        return true;
    }
    return false;
}

} // namespace newsbrain::img
