#ifndef NEWSBRAIN_SMART_IMAGE_ENGINE_HPP
#define NEWSBRAIN_SMART_IMAGE_ENGINE_HPP

#include "article_context_analyzer.hpp"
#include "hero_image_selector.hpp"
#include "image_cache_manager.hpp"
#include "image_candidate_collector.hpp"
#include "image_candidate_ranker.hpp"
#include "image_config.hpp"
#include "image_diagnostic_logger.hpp"
#include "image_duplicate_detector.hpp"
#include "image_placement_engine.hpp"
#include "image_quality_validator.hpp"
#include "image_query_generator.hpp"
#include "image_relevance_scorer.hpp"
#include "image_search_manager.hpp"
#include "image_text_similarity.hpp"
#include "image_types.hpp"
#include "paragraph_context_analyzer.hpp"
#include "paragraph_image_selector.hpp"
#include "visual_content_verifier.hpp"
#include <memory>
#include <string>
#include <vector>

namespace newsbrain::img {

class SmartImageEngine {
public:
    static SmartImageEngine& instance();

    ArticleImageResult processArticle(const ArticleContext& article,
                                      const std::vector<ParagraphContext>& paragraphs,
                                      const ImagePipelineConfig& config = {});

    EnrichedArticle enrichArticle(const std::string& articleId,
                                  const std::string& url,
                                  const std::string& title,
                                  const std::string& summary,
                                  const std::string& content,
                                  const std::string& rawHtml = "",
                                  const std::string& languageHint = "",
                                  const std::string& countryHint = "",
                                  const ImagePipelineConfig& config = {});

    bool isValidImageUrl(const std::string& url) const;
    nlohmann::json diagnosticsForArticle(const std::string& articleIdOrUrl) const;
    void clearCache();

    // Plug in local vision/embedding models (ONNX Runtime / OpenCLIP / SigLIP)
    void setDenseEmbeddingBackend(std::shared_ptr<IDenseEmbeddingBackend> backend);
    void setVisionModelBackend(std::shared_ptr<IVisionModelBackend> backend);

private:
    SmartImageEngine() = default;

    std::vector<ScoredCandidate> evaluateCandidates(const ArticleContext& article,
                                                    const ParagraphContext& contextPara,
                                                    const std::vector<ImageCandidate>& candidates,
                                                    double minScore,
                                                    const std::string& role,
                                                    ParagraphDiagnostic* diag) const;

    ArticleContextAnalyzer articleAnalyzer_;
    ParagraphContextAnalyzer paragraphAnalyzer_;
    ImageQueryGenerator queryGen_;
    ImageCandidateCollector collector_;
    ImageTextSimilarity similarity_;
    VisualContentVerifier verifier_;
    ImageRelevanceScorer scorer_;
    ImageCandidateRanker ranker_;
    ImageDuplicateDetector dupDetector_;
    HeroImageSelector heroSelector_;
    ParagraphImageSelector paraSelector_;
    ImagePlacementEngine placementEngine_;
    ImageCacheManager cache_;
    ImageQualityValidator qualityValidator_;
    ImageDiagnosticLogger diagnostics_;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_SMART_IMAGE_ENGINE_HPP
