#include "../../include/image_intelligence/image_candidate_ranker.hpp"
#include <algorithm>

namespace newsbrain::img {

void ImageCandidateRanker::rank(std::vector<ScoredCandidate>& candidates) const {
    std::sort(candidates.begin(), candidates.end(), [](const ScoredCandidate& a, const ScoredCandidate& b) {
        bool aApproved = (a.status == VerificationStatus::VERIFIED_APPROVED);
        bool bApproved = (b.status == VerificationStatus::VERIFIED_APPROVED);
        if (aApproved != bApproved) return aApproved > bApproved;
        if (a.relevance.relevanceScore != b.relevance.relevanceScore) {
            return a.relevance.relevanceScore > b.relevance.relevanceScore;
        }
        if (a.candidate.isEmbedded != b.candidate.isEmbedded) {
            return a.candidate.isEmbedded > b.candidate.isEmbedded;
        }
        return a.similarity.similarity > b.similarity.similarity;
    });
}

} // namespace newsbrain::img
