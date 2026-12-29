#include "../../include/image_intelligence/paragraph_context_analyzer.hpp"
#include "../../include/image_intelligence/image_config.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <algorithm>
#include <unordered_map>
#include <unordered_set>

namespace newsbrain::img {

static std::vector<std::string> splitPlainParagraphs(const std::string& content) {
    std::vector<std::string> out;
    std::string cur;
    for (size_t i = 0; i < content.size(); ++i) {
        char c = content[i];
        if (c == '\r') continue;
        if (c == '\n') {
            if (i + 1 < content.size() && content[i + 1] == '\n') {
                std::string p = text::trim(cur);
                if (!p.empty()) out.push_back(p);
                cur.clear();
                while (i + 1 < content.size() && content[i + 1] == '\n') ++i;
            } else {
                cur.push_back(' ');
            }
        } else {
            cur.push_back(c);
        }
    }
    std::string tail = text::trim(cur);
    if (!tail.empty()) out.push_back(tail);
    return out;
}

std::vector<ParagraphContext> ParagraphContextAnalyzer::segmentAndAnalyze(const ArticleContext& article) const {
    std::vector<std::string> rawParas;
    if (!article.content.empty()) {
        if (article.content.find("<p") != std::string::npos || article.content.find("<div") != std::string::npos) {
            rawParas = text::stripHtmlTags(article.content);
        } else {
            rawParas = splitPlainParagraphs(article.content);
        }
    } else if (!article.rawHtml.empty()) {
        rawParas = text::stripHtmlTags(article.rawHtml);
    }

    std::vector<ParagraphContext> result;
    std::unordered_set<std::string> seenNorm;
    int idx = 0;

    for (const auto& pRaw : rawParas) {
        std::string pText = text::trim(text::decodeHtmlEntities(pRaw));
        if (pText.empty()) continue;

        // Deduplicate exact repeated paragraphs
        std::string key = text::normalizeMultilingual(pText);
        if (!seenNorm.insert(key).second) continue;

        ParagraphContext pc;
        pc.paragraphId = "p" + std::to_string(idx);
        pc.index = idx;
        pc.text = pText;
        pc.articleTitle = article.title;
        pc.articleSummary = article.summary;
        pc.mainSubject = article.mainSubject;
        pc.language = article.language;

        GeographicContext geo = geoAnalyzer_.analyze(pText);
        pc.country = geo.country.empty() ? article.country : geo.country;
        pc.locations = geo.locations.empty() ? article.locations : geo.locations;

        // Top local keywords
        std::unordered_map<std::string, int> freq;
        for (const auto& tok : text::tokenize(pText)) {
            ++freq[tok];
        }
        std::vector<std::pair<std::string, int>> ranked(freq.begin(), freq.end());
        std::sort(ranked.begin(), ranked.end(), [](const auto& a, const auto& b) {
            return a.second > b.second;
        });
        for (size_t i = 0; i < ranked.size() && pc.keywords.size() < 8; ++i) {
            pc.keywords.push_back(ranked[i].first);
        }

        // Propagate matching article entities present in this paragraph
        std::string normP = text::normalizeMultilingual(pText);
        for (const auto& ent : article.entities) {
            if (!ent.empty() && normP.find(text::normalizeMultilingual(ent)) != std::string::npos) {
                pc.entities.push_back(ent);
            }
        }

        pc.isEligibleForImage = (pText.size() >= RetrievalLimits::minParagraphLength);
        result.push_back(std::move(pc));
        ++idx;
    }

    return result;
}

} // namespace newsbrain::img
