#ifndef NEWSBRAIN_IMAGE_TEXT_SIMILARITY_HPP
#define NEWSBRAIN_IMAGE_TEXT_SIMILARITY_HPP

#include "image_types.hpp"
#include <memory>
#include <vector>

namespace newsbrain::img {

// Pluggable interface for dense image-text embedding models (ONNX Runtime / OpenCLIP / SigLIP)
class IDenseEmbeddingBackend {
public:
    virtual ~IDenseEmbeddingBackend() = default;
    virtual bool isAvailable() const = 0;
    virtual std::string backendName() const = 0;
    // Returns similarity in [0.0, 1.0], or negative if unavailable
    virtual double computeSimilarity(const std::string& text, const ImageCandidate& candidate) const = 0;
};

class ImageTextSimilarity {
public:
    void setDenseBackend(std::shared_ptr<IDenseEmbeddingBackend> backend);

    std::vector<SimilarityResult> compare(const ParagraphContext& context,
                                          const std::vector<ImageCandidate>& candidates) const;

private:
    std::shared_ptr<IDenseEmbeddingBackend> denseBackend_;
    double computeLexicalSimilarity(const std::string& contextText,
                                    const ImageCandidate& candidate,
                                    std::string& detailsOut) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_TEXT_SIMILARITY_HPP
