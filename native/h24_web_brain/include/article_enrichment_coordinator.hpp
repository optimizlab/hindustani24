#ifndef NEWSBRAIN_ARTICLE_ENRICHMENT_COORDINATOR_HPP
#define NEWSBRAIN_ARTICLE_ENRICHMENT_COORDINATOR_HPP

#include "../image_intelligence/image_config.hpp"
#include "../image_intelligence/image_types.hpp"
#include "final_article_validator.hpp"
#include <string>

namespace newsbrain::pipeline {

class ArticleEnrichmentCoordinator {
public:
    newsbrain::img::EnrichedArticle enrichFromJson(const std::string& inputJson) const;

    newsbrain::img::EnrichedArticle enrichFromHtml(const std::string& html,
                                                   const std::string& url,
                                                   const std::string& titleHint = "",
                                                   int maxInlineImages = 3,
                                                   bool skipNetwork = false) const;

    newsbrain::img::EnrichedArticle enrichFromUrl(const std::string& url,
                                                  int maxInlineImages = 3) const;

private:
    FinalArticleValidator validator_;
};

} // namespace newsbrain::pipeline

#endif // NEWSBRAIN_ARTICLE_ENRICHMENT_COORDINATOR_HPP
