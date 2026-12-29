#include "../../include/image_intelligence/image_quality_validator.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"

namespace newsbrain::img {

bool ImageQualityValidator::isValidUrl(const std::string& url) const {
    return !text::isBlacklistedImageUrl(url);
}

bool ImageQualityValidator::validateCandidate(
    const ImageCandidate& candidate,
    const VisualVerificationResult& visual,
    const RelevanceResult& relevance,
    double minScore,
    VerificationStatus& outStatus,
    std::string& outReason) const {
    if (!isValidUrl(candidate.url)) {
        outStatus = VerificationStatus::REJECTED_BLACKLISTED;
        outReason = "url_blacklisted_or_invalid";
        return false;
    }
    if (visual.isLikelyUnrelated) {
        outStatus = VerificationStatus::REJECTED_UNRELATED;
        outReason = visual.explanation.empty() ? "visual_unrelated" : visual.explanation;
        return false;
    }
    if (visual.isLowQuality) {
        outStatus = VerificationStatus::REJECTED_QUALITY;
        outReason = visual.explanation.empty() ? "visual_low_quality" : visual.explanation;
        return false;
    }
    if (visual.isGenericStock) {
        outStatus = VerificationStatus::REJECTED_QUALITY;
        outReason = visual.explanation.empty() ? "generic_stock_image" : visual.explanation;
        return false;
    }
    if (relevance.relevanceScore < minScore) {
        outStatus = VerificationStatus::REJECTED_LOW_SCORE;
        outReason = "relevance_score_below_threshold";
        return false;
    }
    outStatus = VerificationStatus::VERIFIED_APPROVED;
    outReason = "verified_approved";
    return true;
}

} // namespace newsbrain::img
