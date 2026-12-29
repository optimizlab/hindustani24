#ifndef NEWSBRAIN_FINAL_ARTICLE_VALIDATOR_HPP
#define NEWSBRAIN_FINAL_ARTICLE_VALIDATOR_HPP

#include "../image_intelligence/image_types.hpp"

namespace newsbrain::pipeline {

class FinalArticleValidator {
public:
    // Enforces that NO unverified, blacklisted, or duplicate image can enter the approved article.
    // Strips any offending image associations and records validation errors.
    bool validateAndSanitize(newsbrain::img::EnrichedArticle& article) const;
};

} // namespace newsbrain::pipeline

#endif // NEWSBRAIN_FINAL_ARTICLE_VALIDATOR_HPP
