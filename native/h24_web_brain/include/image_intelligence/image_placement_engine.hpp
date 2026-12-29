#ifndef NEWSBRAIN_IMAGE_PLACEMENT_ENGINE_HPP
#define NEWSBRAIN_IMAGE_PLACEMENT_ENGINE_HPP

#include "image_types.hpp"
#include <string>
#include <vector>

namespace newsbrain::img {

class ImagePlacementEngine {
public:
    std::vector<EnrichedParagraph> buildEnrichedParagraphs(
        const std::vector<ParagraphContext>& paragraphs,
        const std::vector<ParagraphImageResult>& imageResults) const;

    std::string buildEnrichedHtml(const std::vector<EnrichedParagraph>& paragraphs) const;

    std::string buildPlainContent(const std::vector<EnrichedParagraph>& paragraphs) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_PLACEMENT_ENGINE_HPP
