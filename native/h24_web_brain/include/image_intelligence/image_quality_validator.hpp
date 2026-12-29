#ifndef NEWSBRAIN_IMAGE_QUALITY_VALIDATOR_HPP
#define NEWSBRAIN_IMAGE_QUALITY_VALIDATOR_HPP

#include "image_types.hpp"
#include <string>

namespace newsbrain::img {

class ImageQualityValidator {
public:
    bool isValidUrl(const std::string& url) const;

    bool validateCandidate(const ImageCandidate& candidate,
                           const VisualVerificationResult& visual,
                           const RelevanceResult& relevance,
                           double minScore,
                           VerificationStatus& outStatus,
                           std::string& outReason) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_QUALITY_VALIDATOR_HPP
