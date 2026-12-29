#include "../../include/image_intelligence/smart_image_engine.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <chrono>
#include <unordered_set>

namespace newsbrain::img {

SmartImageEngine& SmartImageEngine::instance() {
    static SmartImageEngine engine;
    return engine;
}

bool SmartImageEngine::isValidImageUrl(const std::string& url) const {
    return qualityValidator_.isValidUrl(url);
}

nlohmann::json SmartImageEngine::diagnosticsForArticle(const std::string& articleIdOrUrl) const {
    return diagnostics_.forArticleJson(articleIdOrUrl);
}

void SmartImageEngine::clearCache() {
    cache_.clearAll();
    diagnostics_.clear();
}

void SmartImageEngine::setDenseEmbeddingBackend(std::shared_ptr<IDenseEmbeddingBackend> backend) {
    similarity_.setDenseBackend(std::move(backend));
}

void SmartImageEngine::setVisionModelBackend(std::shared_ptr<IVisionModelBackend> backend) {
    verifier_.setVisionBackend(std::move(backend));
}

std::vector<ScoredCandidate> SmartImageEngine::evaluateCandidates(
    const ArticleContext& article,
    const ParagraphContext& contextPara,
    const std::vector<ImageCandidate>& candidates,
    double minScore,
    const std::string& role,
    ParagraphDiagnostic* diag) const {
    if (candidates.empty()) return {};

    auto simResults = similarity_.compare(contextPara, candidates);
    if (diag) {
        for (const auto& s : simResults) {
            diag->candidateUrls.push_back({{"url", s.candidate.url}, {"provider", s.candidate.provider}, {"title", s.candidate.title}});
            diag->similarityScores.push_back(s.toJson());
        }
    }

    // Shortlist top candidates for Stage B visual verification
    std::vector<ImageCandidate> shortlist;
    for (const auto& s : simResults) {
        if (s.similarity >= RelevanceThresholds::stageASimilarityCutoff || s.candidate.isEmbedded) {
            shortlist.push_back(s.candidate);
            if (static_cast<int>(shortlist.size()) >= VisualVerificationConfig{}.maxCandidatesToVerify) break;
        }
    }
    if (shortlist.empty()) {
        // Still allow embedded images through quality check if shortlist empty
        return {};
    }

    auto verResults = verifier_.verify(contextPara, shortlist);
    std::vector<ScoredCandidate> scored;
    scored.reserve(verResults.size());

    for (const auto& v : verResults) {
        if (diag) diag->verificationResults.push_back(v.toJson());

        SimilarityResult simMatch;
        for (const auto& s : simResults) {
            if (s.candidate.url == v.candidate.url) {
                simMatch = s;
                break;
            }
        }

        double effectiveThreshold = v.candidate.isEmbedded ? std::min(minScore, RelevanceThresholds::embeddedMinAcceptable) : minScore;
        RelevanceResult rel = scorer_.score(v.candidate, contextPara, article, simMatch.similarity, v.compatibility, effectiveThreshold);
        if (diag) diag->relevanceScores.push_back({{"url", v.candidate.url}, {"score", rel.relevanceScore}, {"passes", rel.passesThreshold}});

        VerificationStatus status = VerificationStatus::UNVERIFIED;
        std::string reason;
        bool ok = qualityValidator_.validateCandidate(v.candidate, v, rel, effectiveThreshold, status, reason);
        if (diag) {
            if (ok) diag->acceptedCandidates.push_back({{"url", v.candidate.url}, {"score", rel.relevanceScore}, {"reason", reason}});
            else diag->rejectedCandidates.push_back({{"url", v.candidate.url}, {"score", rel.relevanceScore}, {"reason", reason}});
        }

        ScoredCandidate sc;
        sc.candidate = v.candidate;
        sc.similarity = simMatch;
        sc.visual = v;
        sc.relevance = rel;
        sc.status = status;
        sc.placementRole = role;
        scored.push_back(std::move(sc));
    }

    ranker_.rank(scored);
    return scored;
}

ArticleImageResult SmartImageEngine::processArticle(
    const ArticleContext& article,
    const std::vector<ParagraphContext>& paragraphs,
    const ImagePipelineConfig& config) {
    ArticleImageResult result;
    result.articleId = article.articleId;
    result.articleUrl = article.url;

    ImageSearchManager searchManager(config.providers);
    const std::string articleCtxText = article.title + " " + article.summary + " " + text::truncateUtf8(article.content, 600);

    // 1. Collect embedded & source meta images once
    std::vector<ImageCandidate> embeddedRaw;
    if (!article.rawHtml.empty()) {
        auto meta = searchManager.extractSourceMetaImages(article.rawHtml, article.url);
        auto emb = searchManager.extractEmbeddedImages(article.rawHtml, article.url);
        embeddedRaw.insert(embeddedRaw.end(), meta.begin(), meta.end());
        embeddedRaw.insert(embeddedRaw.end(), emb.begin(), emb.end());
    }
    auto embedded = collector_.filterAndNormalize(embeddedRaw, article.url, articleCtxText);
    embedded = dupDetector_.deduplicate(embedded);

    std::unordered_set<std::string> usedCanonicalUrls;
    std::unordered_set<std::string> usedStems;
    auto markUsed = [&](const ImageCandidate& c) {
        usedCanonicalUrls.insert(text::canonicalizeImageUrl(c.url));
        std::string stem = dupDetector_.extractFilenameStem(c.url);
        if (stem.size() >= 10) usedStems.insert(stem);
    };

    // 2. Hero image selection
    ParagraphContext heroCtx;
    heroCtx.paragraphId = "hero";
    heroCtx.index = -1;
    heroCtx.text = article.title + " " + article.summary;
    heroCtx.articleTitle = article.title;
    heroCtx.articleSummary = article.summary;
    heroCtx.mainSubject = article.mainSubject;
    heroCtx.language = article.language;
    heroCtx.country = article.country;
    heroCtx.entities = article.entities;
    heroCtx.locations = article.locations;

    ScoredCandidate heroSelected;
    bool foundHero = false;

    if (!embedded.empty()) {
        auto scored = evaluateCandidates(article, heroCtx, embedded, config.embeddedMinScore, "hero", nullptr);
        foundHero = heroSelector_.selectBest(scored, config.embeddedMinScore, heroSelected);
    }

    if (!foundHero && !config.skipNetwork && !article.url.empty()) {
        auto meta = collector_.filterAndNormalize(searchManager.fetchSourceMetaFromUrl(article.url), article.url, articleCtxText);
        if (!meta.empty()) {
            auto scored = evaluateCandidates(article, heroCtx, meta, config.embeddedMinScore, "hero", nullptr);
            foundHero = heroSelector_.selectBest(scored, config.embeddedMinScore, heroSelected);
        }
    }

    if (!foundHero && !config.skipNetwork) {
        auto heroQueries = queryGen_.generateForHero(article);
        for (const auto& q : heroQueries) {
            std::string cacheKey = "hero|" + q.language + "|" + q.query;
            std::vector<ImageCandidate> cands;
            if (auto cached = cache_.getCandidates(cacheKey)) {
                cands = *cached;
            } else {
                cands = searchManager.searchAllProviders(q.query, RetrievalLimits::maxHeroCandidates);
                cache_.putCandidates(cacheKey, cands);
            }
            cands = collector_.filterAndNormalize(cands, article.url, articleCtxText);
            cands = dupDetector_.deduplicate(cands);
            auto scored = evaluateCandidates(article, heroCtx, cands, config.minAcceptableScore, "hero", nullptr);
            if (heroSelector_.selectBest(scored, config.minAcceptableScore, heroSelected)) {
                foundHero = true;
                break;
            }
        }
    }

    if (foundHero) {
        result.hasHeroImage = true;
        result.heroImage = heroSelected.candidate;
        result.heroRelevance = heroSelected.relevance;
        result.heroVerificationStatus = VerificationStatus::VERIFIED_APPROVED;
        markUsed(heroSelected.candidate);
    }

    // 3. Inline paragraph images
    std::vector<std::string> allParaTexts;
    allParaTexts.reserve(paragraphs.size());
    for (const auto& p : paragraphs) allParaTexts.push_back(p.text);
    auto tfidf = queryGen_.computeTfIdfKeywordsPerParagraph(allParaTexts, 5);

    int assignedInline = 0;
    for (const auto& para : paragraphs) {
        ParagraphImageResult pr;
        pr.paragraphId = para.paragraphId;
        pr.paragraphIndex = para.index;
        pr.placement = "none";

        if (!para.isEligibleForImage || assignedInline >= config.maxInlineImages) {
            result.paragraphImages.push_back(std::move(pr));
            continue;
        }

        ParagraphDiagnostic diag;
        diag.articleId = article.articleId;
        diag.paragraphId = para.paragraphId;
        diag.paragraphIndex = para.index;
        diag.articleLanguage = article.language;
        diag.articleCountry = article.country;
        diag.paragraphText = text::truncateUtf8(para.text, 240);
        diag.processedAtUnix = std::chrono::duration_cast<std::chrono::seconds>(
                                   std::chrono::system_clock::now().time_since_epoch()).count();

        ScoredCandidate selected;
        bool found = false;

        // Priority 1: Unused embedded images from publisher
        if (!embedded.empty()) {
            std::vector<ImageCandidate> unusedEmbedded;
            for (const auto& e : embedded) {
                if (!dupDetector_.checkAgainst(e, usedCanonicalUrls, usedStems).isDuplicate) {
                    unusedEmbedded.push_back(e);
                }
            }
            if (!unusedEmbedded.empty()) {
                auto scored = evaluateCandidates(article, para, unusedEmbedded, config.embeddedMinScore, "inline", &diag);
                if (paraSelector_.selectBest(scored, config.embeddedMinScore, usedCanonicalUrls, usedStems, selected)) {
                    found = true;
                    diag.searchProviderUsed = "embedded";
                }
            }
        }

        // Priority 2: Multi-provider search queries (paragraph-specific)
        if (!found && !config.skipNetwork) {
            auto queries = queryGen_.generateForParagraph(para, article, tfidf);
            diag.generatedQueries = queries;
            for (const auto& q : queries) {
                std::string cacheKey = "cand|" + q.language + "|" + q.query;
                std::vector<ImageCandidate> cands;
                if (auto cached = cache_.getCandidates(cacheKey)) {
                    cands = *cached;
                } else {
                    cands = searchManager.searchAllProviders(q.query, RetrievalLimits::maxCandidatesPerParagraph);
                    cache_.putCandidates(cacheKey, cands);
                }
                diag.candidatesRetrieved += static_cast<int>(cands.size());
                cands = collector_.filterAndNormalize(cands, article.url, para.contextualText());
                cands = dupDetector_.deduplicate(cands);

                auto scored = evaluateCandidates(article, para, cands, config.minAcceptableScore, "inline", &diag);
                if (paraSelector_.selectBest(scored, config.minAcceptableScore, usedCanonicalUrls, usedStems, selected)) {
                    found = true;
                    diag.searchProviderUsed = selected.candidate.provider;
                    break;
                }
            }
        }

        // Priority 3: Article-level contextual fallback (ensures multi-paragraph
        // news articles do not render completely bare, while STILL passing
        // NewsBrain C++ unrelated-term, stock, blacklist, duplicate, and
        // FinalArticleValidator checks).
        if (!found && !config.skipNetwork && assignedInline < config.maxInlineImages) {
            const double relaxedThreshold = std::max(35.0, config.minAcceptableScore - 15.0);
            auto fallbackQueries = queryGen_.generateForHero(article);
            for (const auto& q : fallbackQueries) {
                std::string cacheKey = "hero|" + q.language + "|" + q.query;
                std::vector<ImageCandidate> cands;
                if (auto cached = cache_.getCandidates(cacheKey)) {
                    cands = *cached;
                } else {
                    cands = searchManager.searchAllProviders(q.query, RetrievalLimits::maxHeroCandidates);
                    cache_.putCandidates(cacheKey, cands);
                }
                cands = collector_.filterAndNormalize(cands, article.url, articleCtxText);
                cands = dupDetector_.deduplicate(cands);

                auto scored = evaluateCandidates(article, para, cands, relaxedThreshold, "inline", &diag);
                if (paraSelector_.selectBest(scored, relaxedThreshold, usedCanonicalUrls, usedStems, selected)) {
                    found = true;
                    diag.searchProviderUsed = selected.candidate.provider + "_article_fallback";
                    break;
                }
            }
        }

        if (found) {
            pr.hasImage = true;
            pr.imageUrl = selected.candidate.url;
            pr.imageSource = selected.candidate.provider;
            pr.relevanceScore = selected.relevance.relevanceScore;
            pr.verificationStatus = VerificationStatus::VERIFIED_APPROVED;
            pr.placement = "after_paragraph";
            pr.candidate = selected.candidate;
            pr.relevance = selected.relevance;
            markUsed(selected.candidate);
            ++assignedInline;
            diag.selectedImage = {{"url", pr.imageUrl}, {"source", pr.imageSource}, {"score", pr.relevanceScore}};
        }

        if (config.diagnostics.enabled) {
            diagnostics_.record(diag);
            result.diagnostics.push_back(std::move(diag));
        }
        result.paragraphImages.push_back(std::move(pr));
    }

    return result;
}

EnrichedArticle SmartImageEngine::enrichArticle(
    const std::string& articleId,
    const std::string& url,
    const std::string& title,
    const std::string& summary,
    const std::string& content,
    const std::string& rawHtml,
    const std::string& languageHint,
    const std::string& countryHint,
    const ImagePipelineConfig& config) {
    ArticleContext ctx = articleAnalyzer_.analyze(articleId, url, title, summary, content, rawHtml, languageHint, countryHint);
    cache_.putArticleContext(ctx.articleId, ctx);

    auto paragraphs = paragraphAnalyzer_.segmentAndAnalyze(ctx);
    auto imgResult = processArticle(ctx, paragraphs, config);

    EnrichedArticle out;
    out.articleId = ctx.articleId;
    out.url = ctx.url;
    out.title = ctx.title;
    out.summary = ctx.summary;
    out.language = ctx.language;
    out.country = ctx.country;
    out.region = ctx.region;
    out.category = ctx.category;
    out.eventType = ctx.eventType;
    out.authoritativeEngine = "newsbrain_cpp";
    out.engineVersion = imgResult.engineVersion;

    if (imgResult.hasHeroImage && imgResult.heroVerificationStatus == VerificationStatus::VERIFIED_APPROVED) {
        out.heroImageUrl = imgResult.heroImage.url;
        out.heroImageSource = imgResult.heroImage.provider;
        out.heroRelevanceScore = imgResult.heroRelevance.relevanceScore;
        out.heroVerificationStatus = imgResult.heroVerificationStatus;
    }

    out.paragraphs = placementEngine_.buildEnrichedParagraphs(paragraphs, imgResult.paragraphImages);
    out.enrichedHtml = placementEngine_.buildEnrichedHtml(out.paragraphs);
    out.plainContent = placementEngine_.buildPlainContent(out.paragraphs);
    return out;
}

} // namespace newsbrain::img
