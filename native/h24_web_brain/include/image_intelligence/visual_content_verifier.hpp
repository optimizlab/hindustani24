#ifndef NEWSBRAIN_VISUAL_CONTENT_VERIFIER_HPP
#define NEWSBRAIN_VISUAL_CONTENT_VERIFIER_HPP

#include "image_types.hpp"
#include <memory>
#include <vector>

namespace newsbrain::img {

// Pluggable C++ vision-language verification interface (ONNX Runtime / OpenCLIP / SigLIP / Gemma vision)
class IVisionModelBackend {
public:
    virtual ~IVisionModelBackend() = default;
    virtual bool isAvailable() const = 0;
    virtual std::string backendName() const = 0;
    virtual VisualVerificationResult verifyCandidate(const ParagraphContext& context,
                                                     const ImageCandidate& candidate) const = 0;
};

class VisualContentVerifier {
public:
    void setVisionBackend(std::shared_ptr<IVisionModelBackend> backend);

    std::vector<VisualVerificationResult> verify(const ParagraphContext& context,
                                                 const std::vector<ImageCandidate>& candidates) const;

private:
    std::shared_ptr<IVisionModelBackend> visionBackend_;
    VisualVerificationResult verifyDeterministic(const ParagraphContext& context,
                                                 const ImageCandidate& candidate) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_VISUAL_CONTENT_VERIFIER_HPP
