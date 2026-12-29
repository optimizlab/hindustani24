#ifndef NEWSBRAIN_IMAGE_CONFIG_HPP
#define NEWSBRAIN_IMAGE_CONFIG_HPP

#include <cstdint>
#include <string>
#include <vector>

namespace newsbrain::img {

struct RelevanceThresholds {
    static constexpr double minAcceptable = 55.0;
    static constexpr double embeddedMinAcceptable = 40.0;
    static constexpr double goodMin = 70.0;
    static constexpr double excellentMin = 85.0;
    static constexpr double stageASimilarityCutoff = 0.12;
};

struct RelevanceWeights {
    static constexpr double paragraphSemanticSimilarity = 35.0;
    static constexpr double visualContentCompatibility = 30.0;
    static constexpr double completeArticleContext = 15.0;
    static constexpr double geographicEntityCompatibility = 10.0;
    static constexpr double metadataRelevance = 10.0;
};

struct RetrievalLimits {
    static constexpr int maxCandidatesPerParagraph = 10;
    static constexpr int minCandidatesPerParagraph = 5;
    static constexpr int maxQueriesPerParagraph = 4;
    static constexpr int maxHeroCandidates = 10;
    static constexpr int maxInlineImagesDefault = 3;
    static constexpr size_t maxQueryLength = 90;
    static constexpr size_t minParagraphLength = 30;
};

struct CacheSettings {
    static constexpr size_t maxArticleContextCache = 200;
    static constexpr size_t maxParagraphCache = 500;
    static constexpr size_t maxQueryCache = 500;
    static constexpr size_t maxCandidateCache = 1000;
    static constexpr size_t maxSimilarityCache = 1000;
    static constexpr size_t maxVerificationCache = 1000;
    static constexpr int64_t cacheTtlSeconds = 24 * 3600;
};

struct SearchProviderConfig {
    bool useEmbedded = true;
    bool useSourceMeta = true;
    bool useBing = true;
    bool useDuckDuckGo = true;
    bool useGoogle = true;
    bool useWikipedia = false;
    bool useWikimediaCommons = false;
    int searchTimeoutSeconds = 8;
};

struct VisualVerificationConfig {
    bool enabled = true;
    int maxCandidatesToVerify = 5;
    int timeoutSeconds = 10;
    bool preferLocalVisionModel = true;
};

struct DiagnosticConfig {
    bool enabled = true;
    size_t maxDiagnosticEntries = 500;
};

struct ImagePipelineConfig {
    SearchProviderConfig providers{};
    VisualVerificationConfig verification{};
    DiagnosticConfig diagnostics{};
    int maxInlineImages = RetrievalLimits::maxInlineImagesDefault;
    bool skipNetwork = false;
    bool allowLegacyFallback = false;
    std::string preferredLanguage;
    double minAcceptableScore = RelevanceThresholds::minAcceptable;
    double embeddedMinScore = RelevanceThresholds::embeddedMinAcceptable;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_CONFIG_HPP
