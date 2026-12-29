#ifndef NEWSBRAIN_IMAGE_RELEVANCE_SCORER_HPP
#define NEWSBRAIN_IMAGE_RELEVANCE_SCORER_HPP

#include "image_types.hpp"

namespace newsbrain::img {

class ImageRelevanceScorer {
public:
    RelevanceResult score(const ImageCandidate& candidate,
                          const ParagraphContext& paragraph,
                          const ArticleContext& article,
                          double semanticSimilarity,
                          double visualCompatibility,
                          double threshold) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_RELEVANCE_SCORER_HPP
