#ifndef NEWSBRAIN_PROCESSING_CONTRACT_HPP
#define NEWSBRAIN_PROCESSING_CONTRACT_HPP

#include "article_brain.h"
#include "article_rebuilder.h"
#include "content_sanitizer.hpp"
#include "page_scanner.h"
#include "../../yalla_engine/nlohmann/json.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace newsbrain {

struct NewsProcessingRequest {
    std::string url;
    std::string html;
    std::string source;
    std::string language;
    std::string country;
    std::string titleHint;

    static NewsProcessingRequest fromJson(const nlohmann::json& j) {
        NewsProcessingRequest req;
        if (j.contains("url") && j["url"].is_string()) req.url = j["url"].get<std::string>();
        if (j.contains("html") && j["html"].is_string()) req.html = j["html"].get<std::string>();
        if (j.contains("source") && j["source"].is_string()) req.source = j["source"].get<std::string>();
        if (j.contains("language") && j["language"].is_string()) req.language = j["language"].get<std::string>();
        if (j.contains("country") && j["country"].is_string()) req.country = j["country"].get<std::string>();
        if (j.contains("title_hint") && j["title_hint"].is_string()) req.titleHint = j["title_hint"].get<std::string>();
        return req;
    }
};

struct NewsProcessingResult {
    bool success = false;
    std::string articleJson;
    double confidence = 0.0;
    std::vector<std::string> warnings;
    std::vector<std::string> errors;

    nlohmann::json toJson() const {
        nlohmann::json j;
        j["success"] = success;
        j["article_json"] = articleJson;
        j["confidence"] = confidence;
        j["warnings"] = warnings;
        j["errors"] = errors;
        return j;
    }
};

// Unified, platform-independent entry point for NewsBrain article processing.
// Wraps existing PageScanner -> ArticleBrain -> ArticleRebuilder (with
// ContentSanitizer active) without altering existing C ABI symbols.
class NewsBrainProcessor {
public:
    NewsProcessingResult process(const NewsProcessingRequest& request) const {
        NewsProcessingResult result;

        if (request.html.empty() && request.url.empty()) {
            result.errors.push_back("missing_input: either html or url must be provided");
            return result;
        }

        try {
            PageScanner scanner;
            PageSkeleton skeleton = request.html.empty()
                ? scanner.scan(request.url)
                : scanner.scanHtml(request.html, request.url);

            if (skeleton.candidates.empty()) {
                result.warnings.push_back("no_article_candidate_detected");
            }

            std::vector<ClassifiedNode> classifiedNodes;
            if (!skeleton.candidates.empty()) {
                ArticleBrain brain;
                classifiedNodes = brain.classifyCandidateNodes(skeleton, skeleton.candidates[0]);
            }

            ArticleRebuilder rebuilder;
            NewsArticle article = rebuilder.rebuild(skeleton, classifiedNodes);

            // Apply request hints when page metadata did not provide them.
            if (!request.titleHint.empty() && article.title.empty()) {
                article.title = request.titleHint;
            }
            if (!request.language.empty() && article.language.empty()) {
                article.language = request.language;
            }
            if (!request.source.empty() && article.siteName.empty()) {
                article.siteName = request.source;
            }

            // Record warnings for missing key fields.
            if (article.title.empty()) {
                result.warnings.push_back("missing_title");
            }
            if (article.blocks.empty() && article.plainText.empty()) {
                result.warnings.push_back("empty_article_body");
            }
            if (article.leadImageUrl.empty()) {
                result.warnings.push_back("missing_lead_image");
            }

            // Build structured JSON with request metadata included.
            nlohmann::json articleObj = article.toJson();
            if (!request.source.empty()) articleObj["source"] = request.source;
            if (!request.country.empty()) articleObj["country"] = request.country;
            articleObj["authoritative_engine"] = "newsbrain_cpp";

            result.articleJson = articleObj.dump();
            result.confidence = static_cast<double>(std::clamp(article.confidenceScore, 0.0f, 1.0f));
            result.success = (!article.title.empty() || !article.plainText.empty());
            if (!result.success) {
                result.errors.push_back("extraction_produced_empty_article");
            }
        } catch (const std::exception& e) {
            result.success = false;
            result.errors.push_back(std::string("processing_exception: ") + e.what());
        } catch (...) {
            result.success = false;
            result.errors.push_back("processing_exception: unknown");
        }

        return result;
    }
};

} // namespace newsbrain

#endif // NEWSBRAIN_PROCESSING_CONTRACT_HPP
