#ifndef NEWSBRAIN_IMAGE_QUERY_GENERATOR_HPP
#define NEWSBRAIN_IMAGE_QUERY_GENERATOR_HPP

#include "image_types.hpp"
#include "multilingual_context_engine.hpp"
#include <map>
#include <string>
#include <vector>

namespace newsbrain::img {

class ImageQueryGenerator {
public:
    std::vector<SearchQuery> generateForHero(const ArticleContext& article) const;

    std::vector<SearchQuery> generateForParagraph(
        const ParagraphContext& paragraph,
        const ArticleContext& article,
        const std::map<int, std::vector<std::string>>& tfidfKeywords = {}) const;

    std::map<int, std::vector<std::string>> computeTfIdfKeywordsPerParagraph(
        const std::vector<std::string>& paragraphs,
        size_t topN = 5) const;

private:
    std::string clampQuery(const std::string& q) const;
    MultilingualContextEngine langEngine_;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_QUERY_GENERATOR_HPP
