#include "../../include/article_pipeline/article_enrichment_coordinator.hpp"
#include "../../include/article_brain.h"
#include "../../include/article_rebuilder.h"
#include "../../include/image_intelligence/smart_image_engine.hpp"
#include "../../include/page_scanner.h"
#include "../../../yalla_engine/nlohmann/json.hpp"

namespace newsbrain::pipeline {

newsbrain::img::EnrichedArticle ArticleEnrichmentCoordinator::enrichFromJson(const std::string& inputJson) const {
    using newsbrain::img::ImagePipelineConfig;
    using newsbrain::img::SmartImageEngine;

    auto j = nlohmann::json::parse(inputJson);
    std::string articleId = j.value("article_id", j.value("id", j.value("url", "")));
    std::string url = j.value("url", "");
    std::string title = j.value("title", "");
    std::string summary = j.value("summary", "");
    std::string content = j.value("content", "");
    std::string html = j.value("html", "");
    std::string lang = j.value("language", "");
    std::string country = j.value("country", "");

    ImagePipelineConfig cfg;
    cfg.maxInlineImages = j.value("max_inline_images", 3);
    cfg.skipNetwork = j.value("skip_network", false);
    if (j.contains("min_acceptable_score") && j["min_acceptable_score"].is_number()) {
        cfg.minAcceptableScore = j["min_acceptable_score"].get<double>();
    }

    auto article = SmartImageEngine::instance().enrichArticle(
        articleId, url, title, summary, content, html, lang, country, cfg);
    validator_.validateAndSanitize(article);
    return article;
}

newsbrain::img::EnrichedArticle ArticleEnrichmentCoordinator::enrichFromHtml(
    const std::string& html,
    const std::string& url,
    const std::string& titleHint,
    int maxInlineImages,
    bool skipNetwork) const {
    using newsbrain::img::ImagePipelineConfig;
    using newsbrain::img::SmartImageEngine;

    PageScanner scanner;
    PageSkeleton skeleton = scanner.scanHtml(html, url);

    std::vector<ClassifiedNode> classifiedNodes;
    if (!skeleton.candidates.empty()) {
        ArticleBrain brain;
        classifiedNodes = brain.classifyCandidateNodes(skeleton, skeleton.candidates[0]);
    }
    ArticleRebuilder rebuilder;
    NewsArticle extracted = rebuilder.rebuild(skeleton, classifiedNodes);

    std::string title = !titleHint.empty() ? titleHint : extracted.title;
    std::string content = extracted.plainText;
    std::string summary = extracted.subtitle;

    ImagePipelineConfig cfg;
    cfg.maxInlineImages = maxInlineImages;
    cfg.skipNetwork = skipNetwork;

    auto article = SmartImageEngine::instance().enrichArticle(
        url, url, title, summary, content, html, extracted.language, "", cfg);
    validator_.validateAndSanitize(article);
    return article;
}

newsbrain::img::EnrichedArticle ArticleEnrichmentCoordinator::enrichFromUrl(
    const std::string& url,
    int maxInlineImages) const {
    using newsbrain::img::ImagePipelineConfig;
    using newsbrain::img::SmartImageEngine;

    PageScanner scanner;
    PageSkeleton skeleton = scanner.scan(url);

    std::vector<ClassifiedNode> classifiedNodes;
    if (!skeleton.candidates.empty()) {
        ArticleBrain brain;
        classifiedNodes = brain.classifyCandidateNodes(skeleton, skeleton.candidates[0]);
    }
    ArticleRebuilder rebuilder;
    NewsArticle extracted = rebuilder.rebuild(skeleton, classifiedNodes);

    ImagePipelineConfig cfg;
    cfg.maxInlineImages = maxInlineImages;
    cfg.skipNetwork = false;

    auto article = SmartImageEngine::instance().enrichArticle(
        url, url, extracted.title, extracted.subtitle, extracted.plainText, "", extracted.language, "", cfg);
    validator_.validateAndSanitize(article);
    return article;
}

} // namespace newsbrain::pipeline
