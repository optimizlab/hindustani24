#include "../../include/image_intelligence/image_relevance_scorer.hpp"
#include "../../include/image_intelligence/image_config.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <algorithm>

namespace newsbrain::img {

static double tokenOverlapRatio(const std::vector<std::string>& refTokens,
                                const std::vector<std::string>& candTokens) {
    if (refTokens.empty() || candTokens.empty()) return 0.0;
    int hits = 0;
    for (const auto& rt : refTokens) {
        if (std::find(candTokens.begin(), candTokens.end(), rt) != candTokens.end()) {
            ++hits;
        }
    }
    return std::clamp(static_cast<double>(hits) / std::min<double>(static_cast<double>(refTokens.size()), 6.0), 0.0, 1.0);
}

RelevanceResult ImageRelevanceScorer::score(
    const ImageCandidate& candidate,
    const ParagraphContext& paragraph,
    const ArticleContext& article,
    double semanticSimilarity,
    double visualCompatibility,
    double threshold) const {
    RelevanceResult res;

    double wSemantic = std::clamp(semanticSimilarity, 0.0, 1.0) * RelevanceWeights::paragraphSemanticSimilarity;
    double wVisual = std::clamp(visualCompatibility, 0.0, 1.0) * RelevanceWeights::visualContentCompatibility;

    auto candTokens = text::tokenize(candidate.textualMetadata() + " " + candidate.url);
    auto articleTokens = text::tokenize(article.title + " " + article.summary);
    double artOverlap = tokenOverlapRatio(articleTokens, candTokens);
    if (candidate.isEmbedded) artOverlap = std::max(artOverlap, 0.55);
    double wArticle = artOverlap * RelevanceWeights::completeArticleContext;

    // Geographic / entity compatibility
    double geoScore = 0.0;
    std::string metaNorm = text::normalizeMultilingual(candidate.textualMetadata() + " " + candidate.url);
    if (!paragraph.country.empty() && metaNorm.find(text::normalizeMultilingual(paragraph.country)) != std::string::npos) {
        geoScore += 0.6;
    }
    for (const auto& ent : paragraph.entities) {
        if (!ent.empty() && metaNorm.find(text::normalizeMultilingual(ent)) != std::string::npos) {
            geoScore += 0.4;
            break;
        }
    }
    if (candidate.isEmbedded && geoScore < 0.4) geoScore = 0.4;
    double wGeo = std::clamp(geoScore, 0.0, 1.0) * RelevanceWeights::geographicEntityCompatibility;

    // Metadata quality
    double metaQuality = 0.0;
    if (!candidate.title.empty()) metaQuality += 0.35;
    if (!candidate.alt.empty()) metaQuality += 0.25;
    if (!candidate.caption.empty()) metaQuality += 0.25;
    if (candidate.width >= 600 && candidate.height >= 350) metaQuality += 0.15;
    double wMeta = std::clamp(metaQuality, 0.0, 1.0) * RelevanceWeights::metadataRelevance;

    double total = std::clamp(wSemantic + wVisual + wArticle + wGeo + wMeta, 0.0, 100.0);
    res.relevanceScore = total;
    res.passesThreshold = (total >= threshold);
    res.breakdown = {
        {"paragraph_semantic_similarity", wSemantic},
        {"visual_content_compatibility", wVisual},
        {"complete_article_context", wArticle},
        {"geographic_entity_compatibility", wGeo},
        {"metadata_relevance", wMeta}
    };

    if (res.passesThreshold) {
        if (total >= RelevanceThresholds::excellentMin) res.decisionReason = "excellent_match";
        else if (total >= RelevanceThresholds::goodMin) res.decisionReason = "good_match";
        else res.decisionReason = "acceptable_match";
    } else {
        res.decisionReason = "below_threshold";
    }
    return res;
}

} // namespace newsbrain::img
