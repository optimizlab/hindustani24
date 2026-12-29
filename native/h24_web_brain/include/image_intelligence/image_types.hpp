#ifndef NEWSBRAIN_IMAGE_TYPES_HPP
#define NEWSBRAIN_IMAGE_TYPES_HPP

#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include "../../../yalla_engine/nlohmann/json.hpp"

namespace newsbrain::img {

enum class VerificationStatus {
    UNVERIFIED = 0,
    VERIFIED_APPROVED = 1,
    REJECTED_LOW_SCORE = 2,
    REJECTED_UNRELATED = 3,
    REJECTED_DUPLICATE = 4,
    REJECTED_QUALITY = 5,
    REJECTED_BLACKLISTED = 6
};

inline std::string verificationStatusToString(VerificationStatus s) {
    switch (s) {
        case VerificationStatus::UNVERIFIED: return "UNVERIFIED";
        case VerificationStatus::VERIFIED_APPROVED: return "VERIFIED_APPROVED";
        case VerificationStatus::REJECTED_LOW_SCORE: return "REJECTED_LOW_SCORE";
        case VerificationStatus::REJECTED_UNRELATED: return "REJECTED_UNRELATED";
        case VerificationStatus::REJECTED_DUPLICATE: return "REJECTED_DUPLICATE";
        case VerificationStatus::REJECTED_QUALITY: return "REJECTED_QUALITY";
        case VerificationStatus::REJECTED_BLACKLISTED: return "REJECTED_BLACKLISTED";
    }
    return "UNVERIFIED";
}

struct ImageCandidate {
    std::string url;
    std::string title;
    std::string alt;
    std::string caption;
    std::string provider;       // "embedded", "source_meta", "bing", "duckduckgo", "google", "wikipedia", "wikimedia"
    std::string sourcePageUrl;
    int width = 0;
    int height = 0;
    bool isEmbedded = false;
    bool isLead = false;

    std::string textualMetadata() const {
        return title + " " + alt + " " + caption + " " + sourcePageUrl;
    }

    nlohmann::json toJson() const {
        return {
            {"url", url},
            {"title", title},
            {"alt", alt},
            {"caption", caption},
            {"provider", provider},
            {"source_page_url", sourcePageUrl},
            {"width", width},
            {"height", height},
            {"is_embedded", isEmbedded},
            {"is_lead", isLead}
        };
    }
};

struct SearchQuery {
    std::string query;
    std::string language;   // ISO 639-1 ("ar", "en", "fr", "tr", "es")
    std::string intent;     // "hero", "paragraph_primary", "paragraph_entity", "paragraph_english", "paragraph_fallback"
    int priority = 0;

    nlohmann::json toJson() const {
        return {
            {"query", query},
            {"language", language},
            {"intent", intent},
            {"priority", priority}
        };
    }
};

struct ArticleContext {
    std::string articleId;
    std::string url;
    std::string title;
    std::string summary;
    std::string content;
    std::string rawHtml;
    std::string language = "en";
    std::string country;
    std::string region;
    std::string category;
    std::string eventType;
    std::string mainSubject;
    double sentiment = 0.0;
    std::vector<std::string> keywords;
    std::vector<std::string> entities;
    std::vector<std::string> locations;
    std::vector<std::string> heroQueries;

    nlohmann::json toJson() const {
        return {
            {"article_id", articleId},
            {"url", url},
            {"title", title},
            {"language", language},
            {"country", country},
            {"region", region},
            {"category", category},
            {"event_type", eventType},
            {"main_subject", mainSubject},
            {"sentiment", sentiment},
            {"keywords", keywords},
            {"entities", entities},
            {"locations", locations}
        };
    }
};

struct ParagraphContext {
    std::string paragraphId;    // stable reference e.g. "p0", "p1", ...
    int index = 0;              // original ordering index
    std::string text;
    std::string articleTitle;
    std::string articleSummary;
    std::string mainSubject;
    std::string language = "en";
    std::string country;
    std::vector<std::string> keywords;
    std::vector<std::string> entities;
    std::vector<std::string> locations;
    bool isEligibleForImage = true;

    std::string contextualText() const {
        std::string ctx = text;
        if (!articleTitle.empty()) ctx += " " + articleTitle;
        if (!country.empty()) ctx += " " + country;
        return ctx;
    }

    nlohmann::json toJson() const {
        return {
            {"paragraph_id", paragraphId},
            {"index", index},
            {"text", text},
            {"language", language},
            {"country", country},
            {"keywords", keywords},
            {"entities", entities},
            {"locations", locations},
            {"is_eligible_for_image", isEligibleForImage}
        };
    }
};

struct SimilarityResult {
    ImageCandidate candidate;
    double similarity = 0.0;    // [0.0, 1.0]
    bool dense = false;         // true if produced by ONNX/CLIP/SigLIP dense model
    std::string method = "tfidf_multilingual";
    std::string details;

    nlohmann::json toJson() const {
        return {
            {"url", candidate.url},
            {"similarity", similarity},
            {"dense", dense},
            {"method", method},
            {"details", details}
        };
    }
};

struct VisualVerificationResult {
    ImageCandidate candidate;
    double compatibility = 0.5; // [0.0, 1.0]
    bool isGenericStock = false;
    bool isLikelyUnrelated = false;
    bool isLowQuality = false;
    std::string explanation;
    std::string method = "deterministic_cpp_verifier";

    nlohmann::json toJson() const {
        return {
            {"url", candidate.url},
            {"compatibility", compatibility},
            {"is_generic_stock", isGenericStock},
            {"is_likely_unrelated", isLikelyUnrelated},
            {"is_low_quality", isLowQuality},
            {"explanation", explanation},
            {"method", method}
        };
    }
};

struct RelevanceResult {
    double relevanceScore = 0.0; // [0.0, 100.0]
    bool passesThreshold = false;
    std::string decisionReason;
    std::map<std::string, double> breakdown;

    nlohmann::json toJson() const {
        return {
            {"relevance_score", relevanceScore},
            {"passes_threshold", passesThreshold},
            {"decision_reason", decisionReason},
            {"breakdown", breakdown}
        };
    }
};

struct DuplicateCheckResult {
    bool isDuplicate = false;
    std::string matchedUrl;
    std::string reason;
};

struct ScoredCandidate {
    ImageCandidate candidate;
    SimilarityResult similarity;
    VisualVerificationResult visual;
    RelevanceResult relevance;
    VerificationStatus status = VerificationStatus::UNVERIFIED;
    std::string placementRole = "inline"; // "hero" or "inline"
};

struct ParagraphImageResult {
    std::string paragraphId;
    int paragraphIndex = 0;
    bool hasImage = false;
    std::string imageUrl;
    std::string imageSource;
    double relevanceScore = 0.0;
    VerificationStatus verificationStatus = VerificationStatus::UNVERIFIED;
    std::string placement; // "after_paragraph", "none"
    ImageCandidate candidate;
    RelevanceResult relevance;

    nlohmann::json toJson() const {
        return {
            {"paragraph_id", paragraphId},
            {"paragraph_index", paragraphIndex},
            {"has_image", hasImage},
            {"image_url", imageUrl},
            {"image_source", imageSource},
            {"relevance_score", relevanceScore},
            {"verification_status", verificationStatusToString(verificationStatus)},
            {"placement", placement},
            {"candidate", hasImage ? candidate.toJson() : nlohmann::json(nullptr)},
            {"relevance", relevance.toJson()}
        };
    }
};

struct ParagraphDiagnostic {
    std::string articleId;
    std::string paragraphId;
    int paragraphIndex = 0;
    std::string articleLanguage;
    std::string articleCountry;
    std::string paragraphText;
    std::vector<SearchQuery> generatedQueries;
    std::string searchProviderUsed;
    int candidatesRetrieved = 0;
    std::vector<nlohmann::json> candidateUrls;
    std::vector<nlohmann::json> similarityScores;
    std::vector<nlohmann::json> verificationResults;
    std::vector<nlohmann::json> relevanceScores;
    std::vector<nlohmann::json> acceptedCandidates;
    std::vector<nlohmann::json> rejectedCandidates;
    nlohmann::json selectedImage = nullptr;
    int64_t processedAtUnix = 0;

    nlohmann::json toJson() const {
        nlohmann::json qs = nlohmann::json::array();
        for (const auto& q : generatedQueries) qs.push_back(q.toJson());
        return {
            {"article_id", articleId},
            {"paragraph_id", paragraphId},
            {"paragraph_index", paragraphIndex},
            {"article_language", articleLanguage},
            {"article_country", articleCountry},
            {"paragraph_text", paragraphText},
            {"generated_queries", qs},
            {"search_provider_used", searchProviderUsed},
            {"candidates_retrieved", candidatesRetrieved},
            {"candidate_urls", candidateUrls},
            {"similarity_scores", similarityScores},
            {"verification_results", verificationResults},
            {"relevance_scores", relevanceScores},
            {"accepted_candidates", acceptedCandidates},
            {"rejected_candidates", rejectedCandidates},
            {"selected_image", selectedImage},
            {"processed_at_unix", processedAtUnix}
        };
    }
};

struct ArticleImageResult {
    std::string articleId;
    std::string articleUrl;
    bool hasHeroImage = false;
    ImageCandidate heroImage;
    RelevanceResult heroRelevance;
    VerificationStatus heroVerificationStatus = VerificationStatus::UNVERIFIED;
    std::vector<ParagraphImageResult> paragraphImages;
    std::vector<ParagraphDiagnostic> diagnostics;
    bool processingSkipped = false;
    std::string skipReason;
    std::string engineVersion = "2.0.0-newsbrain-cpp";

    nlohmann::json toJson() const {
        nlohmann::json pList = nlohmann::json::array();
        for (const auto& p : paragraphImages) pList.push_back(p.toJson());
        nlohmann::json dList = nlohmann::json::array();
        for (const auto& d : diagnostics) dList.push_back(d.toJson());
        return {
            {"article_id", articleId},
            {"article_url", articleUrl},
            {"has_hero_image", hasHeroImage},
            {"hero_image", hasHeroImage ? heroImage.toJson() : nlohmann::json(nullptr)},
            {"hero_image_url", hasHeroImage ? heroImage.url : ""},
            {"hero_image_source", hasHeroImage ? heroImage.provider : ""},
            {"hero_relevance_score", heroRelevance.relevanceScore},
            {"hero_verification_status", verificationStatusToString(heroVerificationStatus)},
            {"hero_relevance", heroRelevance.toJson()},
            {"paragraph_images", pList},
            {"diagnostics_count", dList.size()},
            {"processing_skipped", processingSkipped},
            {"skip_reason", skipReason},
            {"engine_version", engineVersion}
        };
    }
};

struct EnrichedParagraph {
    std::string paragraphId;
    int order = 0;
    std::string text;
    bool hasImage = false;
    std::string imageUrl;
    std::string imageSource;
    double imageRelevanceScore = 0.0;
    VerificationStatus verificationStatus = VerificationStatus::UNVERIFIED;
    std::string placement = "none"; // "after_paragraph" or "none"
    std::string caption;

    nlohmann::json toJson() const {
        return {
            {"paragraph_id", paragraphId},
            {"order", order},
            {"text", text},
            {"has_image", hasImage},
            {"image_url", imageUrl},
            {"image_source", imageSource},
            {"image_relevance_score", imageRelevanceScore},
            {"verification_status", verificationStatusToString(verificationStatus)},
            {"placement", placement},
            {"caption", caption}
        };
    }
};

struct EnrichedArticle {
    std::string articleId;
    std::string url;
    std::string title;
    std::string summary;
    std::string language;
    std::string country;
    std::string region;
    std::string category;
    std::string eventType;
    std::string heroImageUrl;
    std::string heroImageSource;
    double heroRelevanceScore = 0.0;
    VerificationStatus heroVerificationStatus = VerificationStatus::UNVERIFIED;
    std::vector<EnrichedParagraph> paragraphs;
    std::string enrichedHtml;
    std::string plainContent;
    bool validated = false;
    std::vector<std::string> validationErrors;
    std::string authoritativeEngine = "newsbrain_cpp";
    std::string engineVersion = "2.0.0-newsbrain-cpp";

    nlohmann::json toJson() const {
        nlohmann::json pList = nlohmann::json::array();
        for (const auto& p : paragraphs) pList.push_back(p.toJson());
        return {
            {"success", validated},
            {"article_id", articleId},
            {"url", url},
            {"title", title},
            {"summary", summary},
            {"language", language},
            {"country", country},
            {"region", region},
            {"category", category},
            {"event_type", eventType},
            {"hero_image_url", heroImageUrl},
            {"hero_image_source", heroImageSource},
            {"hero_relevance_score", heroRelevanceScore},
            {"hero_verification_status", verificationStatusToString(heroVerificationStatus)},
            {"paragraphs", pList},
            {"enriched_html", enrichedHtml},
            {"content", plainContent},
            {"validated", validated},
            {"validation_errors", validationErrors},
            {"authoritative_engine", authoritativeEngine},
            {"engine_version", engineVersion}
        };
    }
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_TYPES_HPP
