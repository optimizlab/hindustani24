#include "../../include/image_intelligence/article_context_analyzer.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include "../../../yalla_engine/arabic_nlp.h"
#include <algorithm>
#include <unordered_map>

namespace newsbrain::img {

ArticleContext ArticleContextAnalyzer::analyze(
    const std::string& articleId,
    const std::string& url,
    const std::string& title,
    const std::string& summary,
    const std::string& content,
    const std::string& rawHtml,
    const std::string& languageHint,
    const std::string& countryHint) const {
    ArticleContext ctx;
    ctx.articleId = articleId.empty() ? url : articleId;
    ctx.url = url;
    ctx.title = text::trim(title);
    ctx.summary = text::trim(summary);
    ctx.content = text::trim(content);
    ctx.rawHtml = rawHtml;

    const std::string combined = ctx.title + " " + ctx.summary + " " + ctx.content;

    // 1. Language detection
    ctx.language = languageHint.empty() ? langEngine_.detectLanguage(combined) : languageHint;

    // 2. Geographic context
    GeographicContext geo = geoAnalyzer_.analyze(ctx.title + " " + ctx.summary + " " +
                                                 text::truncateUtf8(ctx.content, 1200));
    ctx.country = countryHint.empty() ? geo.country : countryHint;
    ctx.region = geo.region;
    ctx.locations = geo.locations;

    // 3. Reuse NewsBrain / yalla_engine NLP analyzer when available
    try {
        AnalysisResult nlp = analyze_article_nlp(ctx.title, ctx.content, ctx.summary);
        ctx.category = nlp.category;
        ctx.eventType = nlp.event_type;
        ctx.sentiment = nlp.sentiment;
        for (const auto& kw : nlp.keywords) {
            if (!kw.empty()) ctx.keywords.push_back(kw);
        }
        for (const auto& ent : nlp.entities) {
            std::string val = !ent.canonical.empty() ? ent.canonical : ent.value;
            if (!val.empty()) ctx.entities.push_back(val);
        }
    } catch (...) {
        // Non-fatal; fallback to lexical extraction below
    }

    // 4. Lexical keyword extraction (guarantees multilingual coverage)
    std::unordered_map<std::string, int> freq;
    for (const auto& tok : text::tokenize(ctx.title + " " + ctx.title + " " + ctx.summary)) {
        ++freq[tok];
    }
    for (const auto& tok : text::tokenize(text::truncateUtf8(ctx.content, 2000))) {
        ++freq[tok];
    }
    std::vector<std::pair<std::string, int>> ranked(freq.begin(), freq.end());
    std::sort(ranked.begin(), ranked.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second) return a.second > b.second;
        return a.first < b.first;
    });

    for (size_t i = 0; i < ranked.size() && ctx.keywords.size() < 12; ++i) {
        if (std::find(ctx.keywords.begin(), ctx.keywords.end(), ranked[i].first) == ctx.keywords.end()) {
            ctx.keywords.push_back(ranked[i].first);
        }
    }

    // 5. Main subject
    if (!ctx.title.empty()) {
        ctx.mainSubject = text::truncateUtf8(ctx.title, 120);
    } else if (!ctx.keywords.empty()) {
        ctx.mainSubject = ctx.keywords.front();
    }

    return ctx;
}

} // namespace newsbrain::img
