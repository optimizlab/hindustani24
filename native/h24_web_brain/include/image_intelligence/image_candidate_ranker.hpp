#ifndef NEWSBRAIN_IMAGE_CANDIDATE_RANKER_HPP
#define NEWSBRAIN_IMAGE_CANDIDATE_RANKER_HPP

#include "image_types.hpp"
#include <vector>

namespace newsbrain::img {

class ImageCandidateRanker {
public:
    void rank(std::vector<ScoredCandidate>& candidates) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_CANDIDATE_RANKER_HPP
