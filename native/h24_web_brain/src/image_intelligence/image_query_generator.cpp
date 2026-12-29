#include "../../include/image_intelligence/image_query_generator.hpp"
#include "../../include/image_intelligence/image_config.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>

namespace newsbrain::img {

std::string ImageQueryGenerator::clampQuery(const std::string& q) const {
    return text::truncateUtf8(text::trim(q), RetrievalLimits::maxQueryLength);
}

std::map<int, std::vector<std::string>> ImageQueryGenerator::computeTfIdfKeywordsPerParagraph(
    const std::vector<std::string>& paragraphs,
    size_t topN) const {
    std::map<int, std::vector<std::string>> result;
    if (paragraphs.empty()) return result;

    std::vector<std::unordered_map<std::string, int>> tfList;
    std::unordered_map<std::string, int> df;
    tfList.reserve(paragraphs.size());

    for (const auto& p : paragraphs) {
        std::unordered_map<std::string, int> tf;
        std::unordered_set<std::string> seen;
        for (const auto& tok : text::tokenize(p)) {
            ++tf[tok];
            if (seen.insert(tok).second) ++df[tok];
        }
        tfList.push_back(std::move(tf));
    }

    const double N = static_cast<double>(paragraphs.size());
    for (size_t i = 0; i < tfList.size(); ++i) {
        std::vector<std::pair<std::string, double>> scores;
        for (const auto& [term, count] : tfList[i]) {
            double idf = std::log((N + 1.0) / (static_cast<double>(df[term]) + 1.0)) + 1.0;
            scores.emplace_back(term, static_cast<double>(count) * idf);
        }
        std::sort(scores.begin(), scores.end(), [](const auto& a, const auto& b) {
            return a.second > b.second;
        });
        std::vector<std::string> top;
        for (size_t k = 0; k < scores.size() && k < topN; ++k) {
            top.push_back(scores[k].first);
        }
        result[static_cast<int>(i)] = std::move(top);
    }
    return result;
}

std::vector<SearchQuery> ImageQueryGenerator::generateForHero(const ArticleContext& article) const {
    std::vector<SearchQuery> queries;
    std::unordered_set<std::string> seen;

    auto addQuery = [&](const std::string& raw, const std::string& lang, const std::string& intent, int priority) {
        std::string q = clampQuery(raw);
        if (q.size() < 3) return;
        std::string key = text::normalizeMultilingual(q);
        if (seen.insert(key).second) {
            queries.push_back({q, lang, intent, priority});
        }
    };

    if (!article.title.empty()) {
        addQuery(article.title, article.language, "hero", 100);
    }

    if (!article.entities.empty()) {
        std::string eq;
        for (size_t i = 0; i < article.entities.size() && i < 3; ++i) {
            if (!eq.empty()) eq += " ";
            eq += article.entities[i];
        }
        if (!article.country.empty() && eq.find(article.country) == std::string::npos) {
            eq += " " + article.country;
        }
        addQuery(eq, article.language, "hero_entity", 90);
    }

    if (!article.keywords.empty()) {
        std::string kq;
        for (size_t i = 0; i < article.keywords.size() && i < 4; ++i) {
            if (!kq.empty()) kq += " ";
            kq += article.keywords[i];
        }
        addQuery(kq, article.language, "hero_keywords", 80);
    }

    auto enTerms = langEngine_.expandToEnglish(article.keywords, article.language);
    if (!enTerms.empty()) {
        std::string eq;
        for (size_t i = 0; i < enTerms.size() && i < 4; ++i) {
            if (!eq.empty()) eq += " ";
            eq += enTerms[i];
        }
        if (!article.country.empty() && eq.find(article.country) == std::string::npos) {
            eq += " " + article.country;
        }
        addQuery(eq, "en", "hero_english", 70);
    }

    return queries;
}

std::vector<SearchQuery> ImageQueryGenerator::generateForParagraph(
    const ParagraphContext& paragraph,
    const ArticleContext& article,
    const std::map<int, std::vector<std::string>>& tfidfKeywords) const {
    std::vector<SearchQuery> queries;
    std::unordered_set<std::string> seen;

    auto addQuery = [&](const std::string& raw, const std::string& lang, const std::string& intent, int priority) {
        if (static_cast<int>(queries.size()) >= RetrievalLimits::maxQueriesPerParagraph) return;
        std::string q = clampQuery(raw);
        if (q.size() < 3) return;
        std::string key = text::normalizeMultilingual(q);
        if (seen.insert(key).second) {
            queries.push_back({q, lang, intent, priority});
        }
    };

    // 1. TF-IDF distinctive keywords for this paragraph + country context
    auto it = tfidfKeywords.find(paragraph.index);
    const std::vector<std::string>& paraKws =
        (it != tfidfKeywords.end() && !it->second.empty()) ? it->second : paragraph.keywords;

    if (!paraKws.empty()) {
        std::string q;
        for (size_t i = 0; i < paraKws.size() && i < 4; ++i) {
            if (!q.empty()) q += " ";
            q += paraKws[i];
        }
        if (!paragraph.country.empty() && q.find(paragraph.country) == std::string::npos) {
            q += " " + paragraph.country;
        }
        addQuery(q, paragraph.language, "paragraph_primary", 100);
    }

    // 2. Paragraph entities + leading keyword
    if (!paragraph.entities.empty()) {
        std::string q = paragraph.entities.front();
        if (!paraKws.empty()) q += " " + paraKws.front();
        if (!paragraph.country.empty()) q += " " + paragraph.country;
        addQuery(q, paragraph.language, "paragraph_entity", 90);
    }

    // 3. Cross-language English query
    auto enTerms = langEngine_.expandToEnglish(paraKws, paragraph.language);
    if (!enTerms.empty()) {
        std::string q;
        for (size_t i = 0; i < enTerms.size() && i < 3; ++i) {
            if (!q.empty()) q += " ";
            q += enTerms[i];
        }
        if (!paragraph.country.empty() && q.find(paragraph.country) == std::string::npos) {
            q += " " + paragraph.country;
        }
        addQuery(q, "en", "paragraph_english", 80);
    }

    // 4. Fallback to article title + top paragraph keyword
    if (!article.title.empty()) {
        std::string q = text::truncateUtf8(article.title, 60);
        if (!paraKws.empty()) q += " " + paraKws.front();
        addQuery(q, article.language, "paragraph_fallback", 60);
    }

    return queries;
}

} // namespace newsbrain::img
