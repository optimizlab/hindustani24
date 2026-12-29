#ifndef NEWSBRAIN_ARTICLE_CONTEXT_ANALYZER_HPP
#define NEWSBRAIN_ARTICLE_CONTEXT_ANALYZER_HPP

#include "image_types.hpp"
#include "multilingual_context_engine.hpp"
#include "geographic_context_analyzer.hpp"

namespace newsbrain::img {

class ArticleContextAnalyzer {
public:
    ArticleContext analyze(const std::string& articleId,
                           const std::string& url,
                           const std::string& title,
                           const std::string& summary,
                           const std::string& content,
                           const std::string& rawHtml = "",
                           const std::string& languageHint = "",
                           const std::string& countryHint = "") const;

private:
    MultilingualContextEngine langEngine_;
    GeographicContextAnalyzer geoAnalyzer_;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_ARTICLE_CONTEXT_ANALYZER_HPP
