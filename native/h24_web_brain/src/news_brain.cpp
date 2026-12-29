#ifndef NEWSBRAIN_EXPORTS
#define NEWSBRAIN_EXPORTS
#endif
#include "../include/news_brain.h"
#include "../include/page_scanner.h"
#include "../include/article_brain.h"
#include "../include/article_rebuilder.h"
#include "../include/processing_contract.hpp"
#include "../include/updater.hpp"
#include "../include/http_fetcher.h"
#include "../include/gemma_backend.h"
#include "../include/article_pipeline/article_enrichment_coordinator.hpp"
#include "../include/image_intelligence/smart_image_engine.hpp"
#include "arabic_nlp.h"
#include <cstring>
#include <iostream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <cctype>
#include <set>
#include <regex>
#include <optional>
#include <vector>

using namespace newsbrain;

static char* duplicateString(const std::string& str) {
    char* copy = new char[str.length() + 1];
    std::strcpy(copy, str.c_str());
    return copy;
}

extern "C" {

NEWSBRAIN_EXPORT const char* newsbrain_get_version() {
    return "1.0.0-newsbrain";
}

NEWSBRAIN_EXPORT void newsbrain_free_string(const char* str) {
    if (str != nullptr) {
        delete[] str;
    }
}

NEWSBRAIN_EXPORT void newsbrain_set_http_fetcher(NewsBrainHttpFetchCallback callback) {
    HttpFetcher::instance().setExternalFetcher(callback);
}

NEWSBRAIN_EXPORT const char* newsbrain_scan_url(const char* url) {
    if (url == nullptr) return nullptr;
    try {
        PageScanner scanner;
        PageSkeleton skeleton = scanner.scan(url);
        std::string jsonStr = skeleton.toJson().dump(2);
        return duplicateString(jsonStr);
    } catch (const std::exception& e) {
        std::cerr << "[newsBrain] Error in newsbrain_scan_url: " << e.what() << std::endl;
        return duplicateString("{\"error\": \"" + std::string(e.what()) + "\"}");
    } catch (...) {
        return duplicateString("{\"error\": \"Unknown error during scan_url\"}");
    }
}

NEWSBRAIN_EXPORT const char* newsbrain_scan_html(const char* html, const char* url) {
    if (html == nullptr) return nullptr;
    try {
        std::string urlStr = (url != nullptr) ? url : "";
        PageScanner scanner;
        PageSkeleton skeleton = scanner.scanHtml(html, urlStr);
        std::string jsonStr = skeleton.toJson().dump(2);
        return duplicateString(jsonStr);
    } catch (const std::exception& e) {
        std::cerr << "[newsBrain] Error in newsbrain_scan_html: " << e.what() << std::endl;
        return duplicateString("{\"error\": \"" + std::string(e.what()) + "\"}");
    } catch (...) {
        return duplicateString("{\"error\": \"Unknown error during scan_html\"}");
    }
}

NEWSBRAIN_EXPORT const char* newsbrain_extract_article_url(const char* url) {
    if (url == nullptr) return nullptr;
    try {
        PageScanner scanner;
        PageSkeleton skeleton = scanner.scan(url);

        std::vector<ClassifiedNode> classifiedNodes;
        if (!skeleton.candidates.empty()) {
            ArticleBrain brain;
            classifiedNodes = brain.classifyCandidateNodes(skeleton, skeleton.candidates[0]);
        }

        ArticleRebuilder rebuilder;
        NewsArticle article = rebuilder.rebuild(skeleton, classifiedNodes);
        std::string jsonStr = article.toJson().dump(2);
        return duplicateString(jsonStr);
    } catch (const std::exception& e) {
        std::cerr << "[newsBrain] Error in newsbrain_extract_article_url: " << e.what() << std::endl;
        return duplicateString("{\"error\": \"" + std::string(e.what()) + "\"}");
    } catch (...) {
        return duplicateString("{\"error\": \"Unknown error during extract_article_url\"}");
    }
}

NEWSBRAIN_EXPORT const char* newsbrain_extract_article_html(const char* html, const char* url) {
    if (html == nullptr) return nullptr;
    try {
        std::string urlStr = (url != nullptr) ? url : "";
        PageScanner scanner;
        PageSkeleton skeleton = scanner.scanHtml(html, urlStr);

        std::vector<ClassifiedNode> classifiedNodes;
        if (!skeleton.candidates.empty()) {
            ArticleBrain brain;
            classifiedNodes = brain.classifyCandidateNodes(skeleton, skeleton.candidates[0]);
        }

        ArticleRebuilder rebuilder;
        NewsArticle article = rebuilder.rebuild(skeleton, classifiedNodes);
        std::string jsonStr = article.toJson().dump(2);
        return duplicateString(jsonStr);
    } catch (const std::exception& e) {
        std::cerr << "[newsBrain] Error in newsbrain_extract_article_html: " << e.what() << std::endl;
        return duplicateString("{\"error\": \"" + std::string(e.what()) + "\"}");
    } catch (...) {
        return duplicateString("{\"error\": \"Unknown error during extract_article_html\"}");
    }
}

// Helper: build a simple JSON object with NLP results using nlohmann::json if available,
// otherwise manual string concatenation.
static std::string build_nlp_json(const std::string& category,
                                  const std::string& subcategory,
                                  double sentiment,
                                  const std::string& event_type,
                                  const std::vector<std::string>& keywords,
                                  const std::vector<NerEntity>& entities,
                                  double confidence) {
    std::ostringstream oss;
    oss << "{";
    oss << "\"category\":\"" << category << "\",";
    oss << "\"subcategory\":\"" << subcategory << "\",";
    oss << "\"sentiment\":" << sentiment << ",";
    oss << "\"event_type\":\"" << event_type << "\",";
    oss << "\"confidence\":" << confidence << ",";
    oss << "\"keywords\":[";
    for (size_t i = 0; i < keywords.size(); ++i) {
        if (i) oss << ",";
        oss << "\"" << keywords[i] << "\"";
    }
    oss << "],";
    oss << "\"entities\":[";
    for (size_t i = 0; i < entities.size(); ++i) {
        if (i) oss << ",";
        oss << "{\"type\":\"" << entities[i].type << "\",";
        oss << "\"value\":\"" << entities[i].value << "\",";
        oss << "\"canonical\":\"" << entities[i].canonical << "\",";
        oss << "\"confidence\":" << entities[i].confidence << "}";
    }
    oss << "]";
    oss << "}";
    return oss.str();
}

NEWSBRAIN_EXPORT const char* newsbrain_classify_article(const char* title, const char* content, const char* summary) {
    if (title == nullptr) return duplicateString("{\"category\":\"general\",\"subcategory\":\"general\",\"sentiment\":0.0,\"event_type\":\"general\",\"confidence\":0.0,\"keywords\":[],\"entities\":[]}");
    std::string t = (title != nullptr) ? title : "";
    std::string c = (content != nullptr) ? content : "";
    std::string s = (summary != nullptr) ? summary : "";
    try {
        AnalysisResult res = analyze_article_nlp(t, c, s);
        std::string json = build_nlp_json(res.category, res.subcategory, res.sentiment, res.event_type, res.keywords, res.entities, res.confidence);
        return duplicateString(json);
    } catch (const std::exception& e) {
        std::cerr << "[newsBrain] Error in newsbrain_classify_article: " << e.what() << std::endl;
        return duplicateString("{\"category\":\"general\",\"subcategory\":\"general\",\"sentiment\":0.0,\"event_type\":\"general\",\"confidence\":0.0,\"keywords\":[],\"entities\":[]}");
    } catch (...) {
        return duplicateString("{\"category\":\"general\",\"subcategory\":\"general\",\"sentiment\":0.0,\"event_type\":\"general\",\"confidence\":0.0,\"keywords\":[],\"entities\":[]}");
    }
}

NEWSBRAIN_EXPORT const char* newsbrain_classify_category(const char* title, const char* content, const char* summary) {
    if (title == nullptr) return duplicateString("general");
    std::string t = (title != nullptr) ? title : "";
    std::string c = (content != nullptr) ? content : "";
    std::string s = (summary != nullptr) ? summary : "";
    try {
        double confidence = 0.0;
        std::string category = classify_category(t, c, s, confidence);
        return duplicateString(category);
    } catch (const std::exception& e) {
        std::cerr << "[newsBrain] Error in newsbrain_classify_category: " << e.what() << std::endl;
        return duplicateString("general");
    } catch (...) {
        return duplicateString("general");
    }
}

NEWSBRAIN_EXPORT double newsbrain_analyze_sentiment(const char* text) {
    if (text == nullptr) return 0.0;
    try {
        return analyze_sentiment(text);
    } catch (...) {
        return 0.0;
    }
}

NEWSBRAIN_EXPORT double newsbrain_score_article_quality(const char* title, const char* content, const char* summary) {
    const std::string t = title ? title : "";
    const std::string c = content ? content : "";
    const std::string s = summary ? summary : "";
    std::string all = t + " " + s + " " + c;
    std::string lower = all;
    std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });

    double score = 0.0;
    if (t.size() >= 25) score += 0.25;
    if (s.size() >= 35) score += 0.15;
    if (c.size() >= 180) score += 0.35;
    if (c.size() >= 500) score += 0.10;
    if (all.find(".") != std::string::npos || all.find("؟") != std::string::npos) score += 0.10;

    const char* blocked[] = {
      "privacy policy", "terms of use", "terms and conditions", "cookie policy",
      "login", "sign in", "register", "subscribe", "advertisement", "sponsored",
      "شروط الاستخدام", "سياسة الخصوصية", "سياسة الاستخدام", "تسجيل الدخول",
      "اشترك", "إعلان", "إعلانات", "ملفات تعريف الارتباط"
    };
    for (const auto* marker : blocked) {
        if (lower.find(marker) != std::string::npos) score -= 0.35;
    }
    if (t.size() < 18 || c.size() < 80) score -= 0.35;
    return std::max(0.0, std::min(1.0, score));
}

/// ── Title cleaning (ports NewsTitleCleaner logic to C++) ────────────────────

static std::string cb_normalizeText(const std::string& raw) {
    std::string out = raw;
    // collapse whitespace
    std::string result;
    bool inSpace = false;
    for (char ch : out) {
        if (std::isspace(static_cast<unsigned char>(ch))) {
            if (!inSpace) { result += ' '; inSpace = true; }
        } else {
            result += ch; inSpace = false;
        }
    }
    // trim
    size_t a = result.find_first_not_of(' ');
    size_t b = result.find_last_not_of(' ');
    if (a == std::string::npos) return "";
    return result.substr(a, b - a + 1);
}

static std::string cb_decodeHtmlEntities(std::string text) {
    if (text.empty() || text.find('&') == std::string::npos) return text;
    static const struct { const char* name; const char* utf8; } named[] = {
        {"quot", "\""}, {"apos", "'"}, {"lt", "<"}, {"gt", ">"}, {"amp", "&"},
        {"nbsp", " "}, {"thinsp", " "}, {"ensp", " "}, {"emsp", " "},
        {"mdash", "\xE2\x80\x94"}, {"ndash", "\xE2\x80\x93"}, {"hellip", "\xE2\x80\xA6"}, {"bull", "\xE2\x80\xA2"},
        {"lsquo", "\xE2\x80\x98"}, {"rsquo", "\xE2\x80\x99"}, {"ldquo", "\xE2\x80\x9C"}, {"rdquo", "\xE2\x80\x9D"},
        {"laquo", "\xC0\xAB"}, {"raquo", "\xC0\xBB"}, {"lsaquo", "\xE2\x80\xB9"}, {"rsaquo", "\xE2\x80\xBA"},
        {"copy", "\xC2\xA9"}, {"reg", "\xC2\xAE"}, {"trade", "\xE2\x84\xA2"}, {"euro", "\xE2\x82\xAC"},
        {"pound", "\xC2\xA3"}, {"yen", "\xC2\xA5"}, {"deg", "\xC2\xB0"}, {"middot", "\xC2\xB7"},
        {"times", "\xC3\x97"}, {"divide", "\xC3\xB7"}
    };
    auto appendUtf8 = [](std::string& out, int code) {
        if (code < 0x80) { out += static_cast<char>(code); }
        else if (code < 0x800) { out += static_cast<char>(0xC0 | (code >> 6)); out += static_cast<char>(0x80 | (code & 0x3F)); }
        else if (code < 0x10000) { out += static_cast<char>(0xE0 | (code >> 12)); out += static_cast<char>(0x80 | ((code >> 6) & 0x3F)); out += static_cast<char>(0x80 | (code & 0x3F)); }
        else { out += static_cast<char>(0xF0 | (code >> 18)); out += static_cast<char>(0x80 | ((code >> 12) & 0x3F)); out += static_cast<char>(0x80 | ((code >> 6) & 0x3F)); out += static_cast<char>(0x80 | (code & 0x3F)); }
    };
    for (int pass = 0; pass < 2; ++pass) {
        std::string next;
        size_t i = 0;
        bool changed = false;
        while (i < text.size()) {
            if (text[i] == '&') {
                size_t semi = text.find(';', i);
                if (semi != std::string::npos && semi - i > 1 && semi - i < 10) {
                    std::string entity = text.substr(i + 1, semi - i - 1);
                    bool found = false;
                    if (entity.size() > 1 && entity[0] == '#') {
                        bool hex = entity[1] == 'x' || entity[1] == 'X';
                        std::string numStr = hex ? entity.substr(2) : entity.substr(1);
                        if (!numStr.empty()) {
                            int code = 0;
                            try { code = std::stoi(numStr, nullptr, hex ? 16 : 10); } catch (...) {}
                            if (code > 0 && code <= 0x10FFFF &&
                                (code < 0xD800 || code > 0xDFFF)) {
                                appendUtf8(next, code);
                                found = true;
                            }
                        }
                    } else {
                        for (const auto& e : named) {
                            if (entity == e.name) { next += e.utf8; found = true; break; }
                        }
                    }
                    if (found) { changed = true; i = semi + 1; continue; }
                }
            }
            next += text[i++];
        }
        text = next;
        if (!changed || text.find('&') == std::string::npos) break;
    }
    return text;
}

static bool cb_isDomain(const std::string& attr) {
    if (attr.find(' ') != std::string::npos) return false;
    static const std::regex domainRe(
        R"(^(?:https?://)?(?:www\.)?[a-z0-9](?:[a-z0-9-]{0,61}[a-z0-9])?(?:\.[a-z0-9-]+)*\.[a-z]{2,10}(?:/[^\s]*)?$)",
        std::regex_constants::icase);
    return std::regex_match(attr, domainRe);
}

static std::string cb_normalizeCompare(std::string s) {
    s = cb_normalizeText(s);
    std::transform(s.begin(), s.end(), s.begin(),
        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    // strip Arabic diacritics & tatweel, normalize alef/teh marbuta
    std::string out;
    for (size_t i = 0; i < s.size(); ++i) {
        unsigned char ch = (unsigned char)s[i];
        if (ch >= 0x064B && ch <= 0x065F) continue; // diacritics
        if (ch == 0x0670 || ch == 0x0640) continue; // tatweel
        if (ch == 0xD8 && i + 1 < s.size()) {
            unsigned char ch2 = (unsigned char)s[i + 1];
            if (ch2 == 0xA3 || ch2 == 0xA7 || ch2 == 0xA2) { out += "\xD8\xA7"; i++; continue; } // أ إ آ -> ا
        }
        if (ch == 0xD9 && i + 1 < s.size()) {
            unsigned char ch2 = (unsigned char)s[i + 1];
            if (ch2 == 0xA5) { out += "\xD9\x87"; i++; continue; } // ة -> ه
            if (ch2 == 0xA4) { out += "\xD9\x8A"; i++; continue; } // ى -> ي
        }
        out += (char)ch;
    }
    return cb_normalizeText(out);
}

static bool cb_matchesMetadata(const std::string& attr, const std::set<std::string>& tokens) {
    if (tokens.empty()) return false;
    std::string normAttr = cb_normalizeCompare(attr);
    if (normAttr.empty()) return false;
    if (tokens.count(normAttr)) return true;
    std::string part;
    for (char ch : normAttr) {
        if (std::isspace((unsigned char)ch) || ch == '-' || ch == '_' || ch == '.' || ch == '/' || ch == '|') {
            if (part.size() >= 3) {
                // skip generic media nouns handled separately
                if (tokens.count(part)) return true;
            }
            part.clear();
        } else {
            part += ch;
        }
    }
    if (part.size() >= 3 && tokens.count(part)) return true;
    for (const auto& tok : tokens) {
        if (tok.size() >= 4 &&
            (normAttr.find(tok) != std::string::npos || tok.find(normAttr) != std::string::npos)) {
            if (normAttr.size() >= 4) return true;
        }
    }
    return false;
}

static bool cb_containsMediaNoun(const std::vector<std::string>& words) {
    static const std::set<std::string> mediaNouns = {
        "جريده","صحيفه","موقع","بوابه","اذاعه","قناه","شبكه","وكاله","مجله","تلفزيون","اونلاين","نيوز","برس",
        "ميديا","الاخباريه","الاخباري",
        "news","times","post","daily","herald","gazette","chronicle","tribune","journal","press","media",
        "network","portal","online","tv","radio","live","magazine","observer","telegraph","express",
        "quotidien","chaîne","chaine","portail","agence","média","hebdo","presse","édition","edition",
        "info","infos","actu","diario","periódico","periodico","noticias","prensa","revista","cadena",
        "edición","edicion","informativo","gazete","gazetesi","haber","haberleri","ajansı","ajansi",
        "dergisi","televizyon","medya"
    };
    for (const auto& w : words) {
        std::string norm = cb_normalizeCompare(w);
        if (mediaNouns.count(norm)) return true;
    }
    return false;
}

static bool cb_looksLikeBrandToken(const std::vector<std::string>& words) {
    if (words.empty() || words.size() > 3) return false;
    for (const auto& w : words) {
        std::string clean;
        for (char ch : w) {
            if (std::isalnum(static_cast<unsigned char>(ch))) clean += ch;
        }
        if (clean.size() < 2) continue;
        bool allUpper = true;
        bool hasUpper = false;
        for (char ch : clean) {
            if (std::islower(static_cast<unsigned char>(ch))) allUpper = false;
            if (std::isupper(static_cast<unsigned char>(ch))) hasUpper = true;
        }
        bool camelOrMixed = false;
        if (!clean.empty() && std::isupper(static_cast<unsigned char>(clean[0]))) {
            for (size_t i = 1; i < clean.size(); ++i) {
                if (std::islower(static_cast<unsigned char>(clean[i]))) { camelOrMixed = true; break; }
            }
        }
        if (allUpper || camelOrMixed) return true;
    }
    return false;
}

struct CbCandidateSplit {
    std::string headline;
    std::string attribution;
    std::string separator;
    bool isTrailing;
};

struct CbScoredCandidate {
    CbCandidateSplit split;
    int score;
    bool strongEvidence;
};

static std::vector<CbCandidateSplit> cb_extractCandidates(const std::string& text) {
    std::vector<CbCandidateSplit> list;

    // Trailing parenthetical
    std::regex parenRe(R"(^(.+?)\s*\(([^()]{2,45})\)\s*$)");
    std::smatch m;
    if (std::regex_match(text, m, parenRe)) {
        list.push_back({cb_normalizeText(m[1]), cb_normalizeText(m[2]), "()", true});
    }

    const std::vector<std::string> separators = {" | "," — "," – "," - "," » "," • "," · "," / "};
    for (const auto& sep : separators) {
        size_t lastIdx = text.rfind(sep);
        if (lastIdx > 0) {
            list.push_back({cb_normalizeText(text.substr(0, lastIdx)), cb_normalizeText(text.substr(lastIdx + sep.size())), sep, true});
        }
        size_t firstIdx = text.find(sep);
        if (firstIdx > 0) {
            list.push_back({cb_normalizeText(text.substr(firstIdx + sep.size())), cb_normalizeText(text.substr(0, firstIdx)), sep, false});
        }
    }

    // Colon separators
    size_t lastColon = text.rfind(':');
    if (lastColon > 0 && lastColon < text.size() - 1) {
        char before = text[lastColon - 1];
        char after = text[lastColon + 1];
        if (!std::isdigit(static_cast<unsigned char>(before)) && after != '/' && !std::isdigit(static_cast<unsigned char>(after))) {
            list.push_back({cb_normalizeText(text.substr(0, lastColon)), cb_normalizeText(text.substr(lastColon + 1)), ":", true});
        }
    }
    size_t firstColon = text.find(':');
    if (firstColon > 0 && firstColon < text.size() - 1) {
        char before = text[firstColon - 1];
        char after = text[firstColon + 1];
        if (!std::isdigit(static_cast<unsigned char>(before)) && after != '/' && !std::isdigit(static_cast<unsigned char>(after))) {
            list.push_back({cb_normalizeText(text.substr(firstColon + 1)), cb_normalizeText(text.substr(0, firstColon)), ":", false});
        }
    }

    return list;
}

static std::set<std::string> cb_buildMetadataTokens(const std::string* sourceName, const std::string* sourceUrl, const std::string* siteName) {
    std::set<std::string> tokens;
    auto addPhrase = [&](const std::string* raw) {
        if (!raw || raw->empty()) return;
        std::string clean = cb_normalizeCompare(*raw);
        if (clean.size() >= 2) tokens.insert(clean);
        std::string part;
        for (char ch : clean) {
            if (std::isspace((unsigned char)ch) || ch == '-' || ch == '_' || ch == '.' || ch == '/' || ch == '|') {
                if (part.size() >= 3) tokens.insert(part);
                part.clear();
            } else {
                part += ch;
            }
        }
        if (part.size() >= 3) tokens.insert(part);
    };
    addPhrase(sourceName);
    addPhrase(siteName);
    if (sourceUrl && !sourceUrl->empty()) {
        size_t schemeEnd = sourceUrl->find("://");
        size_t hostStart = (schemeEnd != std::string::npos) ? schemeEnd + 3 : 0;
        size_t hostEnd = sourceUrl->find_first_of("/?#", hostStart);
        std::string host = (hostEnd == std::string::npos) ? sourceUrl->substr(hostStart) : sourceUrl->substr(hostStart, hostEnd - hostStart);
        std::transform(host.begin(), host.end(), host.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        if (!host.empty() && host.rfind("www.", 0) == 0) host = host.substr(4);
        if (!host.empty()) {
            tokens.insert(host);
            size_t dot = host.find('.');
            if (dot != std::string::npos) tokens.insert(host.substr(0, dot));
        }
    }
    return tokens;
}

static std::optional<CbScoredCandidate> cb_evaluateCandidate(const CbCandidateSplit& split, const std::set<std::string>& metadataTokens) {
    std::string attr = split.attribution;
    std::string head = split.headline;
    attr = cb_normalizeText(attr);
    head = cb_normalizeText(head);
    if (attr.empty() || head.empty()) return std::nullopt;

    static const std::regex yearNumRe(R"(^[\d\s.,:%+-]+$)");
    std::string attrLower = attr;
    std::transform(attrLower.begin(), attrLower.end(), attrLower.begin(),
        [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    if (std::regex_match(attrLower, yearNumRe)) return std::nullopt;

    int score = 0;
    bool strongEvidence = false;

    if (cb_matchesMetadata(attr, metadataTokens)) { score += 75; strongEvidence = true; }
    if (cb_isDomain(attr)) { score += 75; strongEvidence = true; }
    {
        std::vector<std::string> attrWords;
        std::string part;
        for (char ch : attr) {
            if (std::isspace((unsigned char)ch)) { if (!part.empty()) { attrWords.push_back(part); part.clear(); } }
            else part += ch;
        }
        if (!part.empty()) attrWords.push_back(part);
        if (cb_containsMediaNoun(attrWords)) { score += 45; strongEvidence = true; }
    }

    if (split.isTrailing) {
        if (split.separator == "|" || split.separator == "•" || split.separator == "·" || split.separator == "»") {
            score += 35;
        } else if (split.separator == "—" || split.separator == "–" || split.separator == "-" || split.separator == "()") {
            score += 22;
        } else if (split.separator == ":") {
            score += 8;
        }
    } else {
        if (split.separator == "|" || split.separator == "»") score += 20;
        else if (split.separator == ":") score += 12;
    }

    CbScoredCandidate result;
    result.split = split;
    result.score = score;
    result.strongEvidence = strongEvidence;
    return result;
}

/// ── NEWSBRAIN EXPORTS ───────────────────────────────────────────────────────

NEWSBRAIN_EXPORT double newsbrain_score_article_quality_full(const char* title, const char* content, const char* summary) {
    const std::string t = title ? title : "";
    const std::string c = content ? content : "";
    const std::string s = summary ? summary : "";

    double extractionCompleteness = 0.0;
    if (!c.empty()) {
        size_t srcLen = c.size();
        size_t cleanLen = c.size();
        double ratio = (double)cleanLen / (double)std::max<size_t>(1, srcLen);
        extractionCompleteness = std::min(1.0, ratio);
    }

    double headlineBodyRelevance = 0.0;
    if (!t.empty() && !c.empty()) {
        std::set<std::string> hTokens;
        std::string tok;
        for (char ch : t) {
            if (std::isalnum(static_cast<unsigned char>(ch)) || (unsigned char)ch >= 0x0600) {
                tok += static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
            } else {
                if (tok.size() >= 3) hTokens.insert(tok);
                tok.clear();
            }
        }
        if (tok.size() >= 3) hTokens.insert(tok);
        int common = 0;
        for (const auto& h : hTokens) {
            if (c.find(h) != std::string::npos) common++;
        }
        if (!hTokens.empty()) headlineBodyRelevance = (double)common / (double)hTokens.size();
    }

    int paraCount = 1;
    for (char ch : c) if (ch == '\n') paraCount++;
    int coherent = 0;
    size_t start = 0;
    while (start < c.size()) {
        size_t end = c.find("\n\n", start);
        if (end == std::string::npos) end = c.size();
        std::string para = c.substr(start, end - start);
        if (para.size() >= 20) {
            bool hasEnding = (para.find('.') != std::string::npos) ||
                             (para.find("؟") != std::string::npos) ||
                             (para.find('!') != std::string::npos);
            if (hasEnding) coherent++;
        }
        start = end + 2;
    }
    double paragraphCoherence = (double)coherent / (double)paraCount;

    double duplicateContentPenalty = 1.0;
    double sentenceCompleteness = paragraphCoherence;
    double sourceConsistency = 0.8;
    double languageQuality = 0.8;
    double factualGrounding = 0.8;

    double overall = extractionCompleteness * 0.15 +
                     headlineBodyRelevance * 0.15 +
                     paragraphCoherence * 0.15 +
                     duplicateContentPenalty * 0.10 +
                     sentenceCompleteness * 0.10 +
                     sourceConsistency * 0.10 +
                     languageQuality * 0.10 +
                     factualGrounding * 0.15;
    return std::max(0.0, std::min(1.0, overall));
}

/// ── Title cleaning C++ implementation ──────────────────────────────────────

NEWSBRAIN_EXPORT const char* newsbrain_clean_title(const char* title, const char* source_name, const char* source_url, const char* site_name) {
    if (title == nullptr) return duplicateString("{\"cleaned_title\":\"\",\"attribution_detected\":0,\"attribution_text\":\"\",\"confidence\":\"low\",\"cleaning_applied\":0}");
    try {
        std::string raw = title;
        std::string normalized = cb_normalizeText(raw);
        if (normalized.empty()) {
            return duplicateString("{\"cleaned_title\":\"\",\"attribution_detected\":0,\"attribution_text\":\"\",\"confidence\":\"low\",\"cleaning_applied\":0}");
        }

        std::string sn = source_name ? source_name : "";
        std::string su = source_url ? source_url : "";
        std::string si = site_name ? site_name : "";
        auto metadataTokens = cb_buildMetadataTokens(
            sn.empty() ? nullptr : &sn,
            su.empty() ? nullptr : &su,
            si.empty() ? nullptr : &si
        );

        auto candidates = cb_extractCandidates(normalized);
        bool bestFound = false;
        CbScoredCandidate best;
        int bestScore = -1;
        for (const auto& cand : candidates) {
            auto scored = cb_evaluateCandidate(cand, metadataTokens);
            if (!scored) continue;
            if (scored->score > bestScore) {
                bestScore = scored->score;
                best = *scored;
                bestFound = true;
            }
        }

        // Simplified: if no strong candidate, return normalized as-is.
        std::string cleaned = normalized;
        bool attributionDetected = false;
        std::string attributionText;
        std::string confidence = "low";
        int cleaningApplied = 0;

        if (bestFound && bestScore >= 35) {
            cleaned = cb_normalizeText(best.split.headline);
            attributionDetected = true;
            attributionText = best.split.attribution;
            cleaningApplied = (cleaned != normalized) ? 1 : 0;
            if (bestScore >= 65) confidence = "high";
            else confidence = "medium";
            // basic validity
            if (cleaned.size() < 8) {
                cleaned = normalized;
                attributionDetected = true;
                confidence = "medium";
                cleaningApplied = 0;
            }
        }

        auto escapeJsonString = [](const std::string& input) -> std::string {
            std::string out;
            out.reserve(input.size() + 8);
            for (unsigned char c : input) {
                switch (c) {
                    case '\"': out += "\\\""; break;
                    case '\\': out += "\\\\"; break;
                    case '\b': out += "\\b"; break;
                    case '\f': out += "\\f"; break;
                    case '\n': out += "\\n"; break;
                    case '\r': out += "\\r"; break;
                    case '\t': out += "\\t"; break;
                    default:
                        if (c < 0x20) {
                            char buf[8];
                            std::snprintf(buf, sizeof(buf), "\\u%04x", c);
                            out += buf;
                        } else {
                            out.push_back(static_cast<char>(c));
                        }
                }
            }
            return out;
        };

        std::ostringstream oss;
        oss << "{\"cleaned_title\":\"" << escapeJsonString(cleaned) << "\",";
        oss << "\"attribution_detected\":" << (attributionDetected ? "true" : "false") << ",";
        oss << "\"attribution_text\":\"" << escapeJsonString(attributionText) << "\",";
        oss << "\"confidence\":\"" << escapeJsonString(confidence) << "\",";
        oss << "\"cleaning_applied\":" << (cleaningApplied ? "true" : "false") << "}";
        return duplicateString(oss.str());
    } catch (const std::exception& e) {
        std::string err = "{\"cleaned_title\":\"\",\"attribution_detected\":0,\"attribution_text\":\"\",\"confidence\":\"low\",\"cleaning_applied\":0,\"error\":\"" + std::string(e.what()) + "\"}";
        return duplicateString(err);
    } catch (...) {
        return duplicateString("{\"cleaned_title\":\"\",\"attribution_detected\":0,\"attribution_text\":\"\",\"confidence\":\"low\",\"cleaning_applied\":0,\"error\":\"unknown\"}");
    }
}

/// ── HTML entity decoding ────────────────────────────────────────────────────

NEWSBRAIN_EXPORT const char* newsbrain_decode_html_entities(const char* text) {
    if (text == nullptr) return duplicateString("");
    try {
        std::string decoded = cb_decodeHtmlEntities(text);
        return duplicateString(decoded);
    } catch (...) {
        return duplicateString(text);
    }
}

/// ── Domain extraction ───────────────────────────────────────────────────────

NEWSBRAIN_EXPORT const char* newsbrain_extract_domain(const char* url) {
    if (url == nullptr) return duplicateString("");
    try {
        std::string u = url;
        size_t schemeEnd = u.find("://");
        size_t hostStart = (schemeEnd != std::string::npos) ? schemeEnd + 3 : 0;
        size_t hostEnd = u.find_first_of("/?#", hostStart);
        std::string host = (hostEnd == std::string::npos) ? u.substr(hostStart) : u.substr(hostStart, hostEnd - hostStart);
        std::transform(host.begin(), host.end(), host.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        if (!host.empty() && host.rfind("www.", 0) == 0) host = host.substr(4);
        return duplicateString(host.empty() ? u : host);
    } catch (...) {
        return duplicateString(url);
    }
}

/// ── Domain to name ──────────────────────────────────────────────────────────

NEWSBRAIN_EXPORT const char* newsbrain_domain_to_name(const char* domain) {
    if (domain == nullptr) return duplicateString("");
    try {
        std::string lc = domain;
        std::transform(lc.begin(), lc.end(), lc.begin(),
            [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        const char* name = nullptr;
        if (lc.find("hespress") != std::string::npos) name = "هسبريس";
        else if (lc.find("le360") != std::string::npos) name = "Le360";
        else if (lc.find("alyaoum24") != std::string::npos) name = "اليوم 24";
        else if (lc.find("almountakhab") != std::string::npos) name = "المنتخب";
        else if (lc.find("chouftv") != std::string::npos) name = "شوف تيفي";
        else if (lc.find("febrayer") != std::string::npos) name = "فبراير";
        else if (lc.find("rue20") != std::string::npos) name = "زنقة 20";
        else if (lc.find("barlamane") != std::string::npos) name = "برلمان.كوم";
        else if (lc.find("al3omk") != std::string::npos) name = "العمق المغربي";
        else if (lc.find("ifada") != std::string::npos) name = "إفادة";
        else if (lc.find("aljazeera") != std::string::npos) name = "الجزيرة";
        else if (lc.find("alarabiya") != std::string::npos) name = "العربية";
        else if (lc.find("skynews") != std::string::npos) name = "سكاي نيوز";
        else if (lc.find("bbc") != std::string::npos) name = "BBC عربي";
        else if (lc.find("france24") != std::string::npos) name = "فرانس 24";
        else name = lc.empty() ? "مصدر إخباري" : lc.c_str();
        return duplicateString(name);
    } catch (...) {
        return duplicateString(domain);
    }
}

/// ── Freshness check ─────────────────────────────────────────────────────────

NEWSBRAIN_EXPORT int newsbrain_compute_freshness(const char* publish_date) {
    if (publish_date == nullptr) return 1;
    std::string raw = publish_date;
    if (raw.empty()) return 1;
    raw = cb_normalizeText(raw);
    // Try epoch ms
    bool isEpoch = true;
    for (char ch : raw) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) { isEpoch = false; break; }
    }
    std::time_t now = std::time(nullptr);
    std::tm* nowTm = std::gmtime(&now);
    std::tm cutoff = *nowTm;
    cutoff.tm_mon -= 3;
    std::mktime(&cutoff);

    std::time_t parsed = 0;
    if (isEpoch) {
        long long epoch = std::stoll(raw);
        parsed = epoch > 100000000000LL ? (std::time_t)(epoch / 1000) : (std::time_t)epoch;
    } else {
        // Simple ISO-8601 parse: YYYY-MM-DD...
        int y = 0, m = 0, d = 0;
        if (sscanf(raw.c_str(), "%d-%d-%d", &y, &m, &d) == 3 && y > 1900) {
            std::tm ptm = {};
            ptm.tm_year = y - 1900;
            ptm.tm_mon = m - 1;
            ptm.tm_mday = d;
            parsed = std::mktime(&ptm);
        }
    }
    if (parsed == 0) return 1; // unknown — keep
    return parsed > std::mktime(&cutoff) ? 1 : 0;
}

/// ── Paragraph splitting ─────────────────────────────────────────────────────

NEWSBRAIN_EXPORT const char* newsbrain_split_paragraphs(const char* text) {
    if (text == nullptr) return duplicateString("[]");
    try {
        std::string t = text;
        std::vector<std::string> parts;
        size_t start = 0;
        while (start < t.size()) {
            size_t end = t.find("\n\n", start);
            if (end == std::string::npos) end = t.size();
            std::string part = t.substr(start, end - start);
            // trim
            size_t a = part.find_first_not_of(" \t\r\n");
            size_t b = part.find_last_not_of(" \t\r\n");
            if (a != std::string::npos && b != std::string::npos) {
                parts.push_back(part.substr(a, b - a + 1));
            }
            start = end + 2;
        }
        if (parts.empty()) {
            std::string trimmed = cb_normalizeText(t);
            if (!trimmed.empty()) parts.push_back(trimmed);
        }

        std::ostringstream oss;
        oss << "[";
        for (size_t i = 0; i < parts.size(); ++i) {
            if (i) oss << ",";
            oss << "\"";
            for (char ch : parts[i]) {
                if (ch == '"') oss << "\\\"";
                else if (ch == '\\') oss << "\\\\";
                else if (ch == '\n') oss << "\\n";
                else if (ch == '\r') oss << "\\r";
                else if (ch == '\t') oss << "\\t";
                else oss << ch;
            }
            oss << "\"";
        }
        oss << "]";
        return duplicateString(oss.str());
    } catch (...) {
        return duplicateString("[]");
    }
}

/// Press-editor AI validation: returns 1.0 when the item looks like a real
/// news article, 0.0 when it is a section header, category page, nav link,
/// year digest, roundup, or any non-article boilerplate. Works across Arabic
/// and all other languages.
NEWSBRAIN_EXPORT int newsbrain_is_real_news(const char* title, const char* content, const char* summary, const char* url) {
    const std::string t = title ? title : "";
    const std::string c = content ? content : "";
    const std::string s = summary ? summary : "";
    const std::string u = url ? url : "";
    std::string all = t + " " + s + " " + c;
    std::string lower = all;
    std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });

    // ── 0. Title must be substantive ──
    if (t.empty()) return 0;

    // ── 1. Reject obvious section/category/page boilerplate by keyword ──
    static const char* sectionMarkers[] = {
        // Arabic section / category labels
        "الأخبار التقنية", "الأخبار الاقتصادية", "الأخبار الرياضية",
        "الأخبار السياسية", "الأخبار العامة", "الأخبار المحلية",
        "الأخبار العالمية", "الأخبار", "أخبار", "تقنية", "تكنولوجيا",
        "اقتصاد", "اقتصادية", "أعمال", "سياسة", "رياضة", "فن",
        "ثقافة", "منوعات", "عالم", "دولي", "محليات", "محلي", "صحة", "علوم",
        "سفر", "سياحة", "ألعاب", "تعليم", "حوادث", "ميديا", "فيديو", "صور",
        "بث مباشر", "مباشر", "عاجل", "حصري", "رأي", "مقالات", "تحقيقات",
        "البطولات", "بطولات", "أسود العالم", "الدوري", "كأس", "أهم البطولات",
        // English section / category labels
        "news", "markets", "business", "tech", "technology", "world", "sports",
        "health", "science", "culture", "entertainment", "features", "opinion",
        "analysis", "review", "reviews", "lifestyle", "travel", "fashion", "food",
        "cars", "automobile", "property", "real estate", "futures", "commodities",
        "stocks", "shares", "finance", "economy",
        "home", "homepage", "index", "main",
    };
    for (const auto* m : sectionMarkers) {
        if (lower.find(m) != std::string::npos) {
            // Only reject when the title is short / mostly the section word.
            size_t titleLen = t.size();
            if (titleLen <= 60) return 0;
        }
    }

    // ── 2. Reject titles that are pure section vocabulary ──
    // Tokenize on whitespace and punctuation.
    std::string tokenBuf;
    std::vector<std::string> tokens;
    for (char ch : t) {
        if (std::isalnum(static_cast<unsigned char>(ch)) ||
            (static_cast<unsigned char>(ch) >= 0x0600 && static_cast<unsigned char>(ch) <= 0x06FF)) {
            tokenBuf += std::tolower(static_cast<unsigned char>(ch));
        } else {
            if (!tokenBuf.empty()) { tokens.push_back(tokenBuf); tokenBuf.clear(); }
        }
    }
    if (!tokenBuf.empty()) tokens.push_back(tokenBuf);

    if (!tokens.empty() && tokens.size() <= 6) {
        bool allSection = true;
        for (const auto& tok : tokens) {
            bool isSection = false;
            for (const auto* m : sectionMarkers) {
                if (tok == m) { isSection = true; break; }
            }
            if (!isSection) { allSection = false; break; }
        }
        if (allSection) return 0;
    }

    // ── 3. Reject year round-ups / digests / best-of ──
    static const char* digestSignals[] = {
        "حصاد عام", "حصاد السنة", "مراجعة عام", "ملخص عام", "أهم الأخبار",
        "أبرز الأحداث", "year in review", "year roundup", "roundup",
        "best of", "top stories", "award winners", "awards",
    };
    for (const auto* m : digestSignals) {
        if (lower.find(m) != std::string::npos) return 0;
    }

    // ── 4. Reject tutorial / how-to / course content ──
    static const char* tutorialSignals[] = {
        "دورة", "دورات", "كورس", "كورسات", "درس", "دروس", "تدريب", "تدريبات",
        "تعليم", "كيفية", "طريقة", "خطوات", "دليل", "إرشادات", "شرح", "شرحات",
        "tutorial", "tutorials", "course", "courses", "lesson", "lessons",
        "training", "how to", "how-to", "guide", "guides", "manual", "walkthrough",
        "step by step", "learn",
    };
    for (const auto* m : tutorialSignals) {
        if (lower.find(m) != std::string::npos) return 0;
    }

    // ── 5. Content must look like a real article body ──
    size_t contentLen = c.size();
    size_t summaryLen = s.size();
    if (contentLen < 120 && summaryLen < 60) return 0;

    // Must contain narrative punctuation (sentence endings) — real articles do.
    bool hasSentenceEnding = (c.find('.') != std::string::npos) ||
                             (c.find("؟") != std::string::npos) ||
                             (c.find('!') != std::string::npos) ||
                             (c.find("।") != std::string::npos);
    if (!hasSentenceEnding && contentLen < 300) return 0;

    // ── 6. URL-level hints: reject homepage / category / tag URLs ──
    std::string lowerUrl = u;
    std::transform(lowerUrl.begin(), lowerUrl.end(), lowerUrl.begin(), [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    static const char* nonArticleUrlSegments[] = {
        "/category/", "/categories/", "/tag/", "/tags/",
        "/author/", "/authors/", "/search", "/archive", "/archives",
        "/home", "/index", "/page/", "/live", "/video", "/videos",
        "/gallery", "/photos", "/opinion", "/opinions",
        "/section", "/sections", "/topic/", "/topics/",
    };
    for (const auto* seg : nonArticleUrlSegments) {
        if (lowerUrl.find(seg) != std::string::npos) return 0;
    }

    return 1;
}

NEWSBRAIN_EXPORT int newsbrain_gemma_load(
    const char* model_path,
    int32_t ctx_size,
    int32_t n_gpu_layers,
    int32_t n_threads
) {
    return gemma_backend_load(model_path, ctx_size, n_gpu_layers, n_threads);
}

NEWSBRAIN_EXPORT void newsbrain_gemma_unload() {
    gemma_backend_unload();
}

NEWSBRAIN_EXPORT int newsbrain_gemma_is_loaded() {
    return gemma_backend_is_loaded();
}

NEWSBRAIN_EXPORT const char* newsbrain_gemma_classify(
    const char* title,
    const char* content,
    const char* summary
) {
    return gemma_backend_classify(title, content, summary);
}

NEWSBRAIN_EXPORT double newsbrain_gemma_sentiment(const char* text) {
    return gemma_backend_sentiment(text);
}

NEWSBRAIN_EXPORT const char* newsbrain_gemma_summarize(
    const char* text,
    int32_t max_length
) {
    return gemma_backend_summarize(text, max_length);
}

NEWSBRAIN_EXPORT int newsbrain_gemma_is_real_news(
    const char* title,
    const char* content,
    const char* summary,
    const char* url
) {
    return gemma_backend_is_real_news(title, content, summary, url);
}

NEWSBRAIN_EXPORT const char* newsbrain_gemma_embed(const char* text) {
    return gemma_backend_embed(text);
}

NEWSBRAIN_EXPORT void newsbrain_gemma_free_string(const char* str) {
    gemma_backend_free_string(str);
}

NEWSBRAIN_EXPORT const char* newsbrain_gemma_version() {
    return gemma_backend_version();
}

NEWSBRAIN_EXPORT const char* newsbrain_gemma_last_error() {
    return gemma_backend_last_error();
}

NEWSBRAIN_EXPORT const char* newsbrain_enrich_article_json(const char* article_json) {
    if (article_json == nullptr) {
        return duplicateString("{\"success\":false,\"error\":\"null article_json\"}");
    }
    try {
        newsbrain::pipeline::ArticleEnrichmentCoordinator coordinator;
        auto enriched = coordinator.enrichFromJson(article_json);
        return duplicateString(enriched.toJson().dump());
    } catch (const std::exception& e) {
        return duplicateString("{\"success\":false,\"error\":\"" + std::string(e.what()) + "\"}");
    } catch (...) {
        return duplicateString("{\"success\":false,\"error\":\"unknown error in enrich_article_json\"}");
    }
}

NEWSBRAIN_EXPORT const char* newsbrain_enrich_article_html(
    const char* html,
    const char* url,
    const char* title_hint,
    int32_t max_inline_images,
    int32_t skip_network
) {
    if (html == nullptr) {
        return duplicateString("{\"success\":false,\"error\":\"null html\"}");
    }
    try {
        newsbrain::pipeline::ArticleEnrichmentCoordinator coordinator;
        auto enriched = coordinator.enrichFromHtml(
            html,
            url ? url : "",
            title_hint ? title_hint : "",
            max_inline_images >= 0 ? max_inline_images : 3,
            skip_network != 0
        );
        return duplicateString(enriched.toJson().dump());
    } catch (const std::exception& e) {
        return duplicateString("{\"success\":false,\"error\":\"" + std::string(e.what()) + "\"}");
    } catch (...) {
        return duplicateString("{\"success\":false,\"error\":\"unknown error in enrich_article_html\"}");
    }
}

NEWSBRAIN_EXPORT const char* newsbrain_enrich_article_url(
    const char* url,
    int32_t max_inline_images
) {
    if (url == nullptr) {
        return duplicateString("{\"success\":false,\"error\":\"null url\"}");
    }
    try {
        newsbrain::pipeline::ArticleEnrichmentCoordinator coordinator;
        auto enriched = coordinator.enrichFromUrl(url, max_inline_images >= 0 ? max_inline_images : 3);
        return duplicateString(enriched.toJson().dump());
    } catch (const std::exception& e) {
        return duplicateString("{\"success\":false,\"error\":\"" + std::string(e.what()) + "\"}");
    } catch (...) {
        return duplicateString("{\"success\":false,\"error\":\"unknown error in enrich_article_url\"}");
    }
}

NEWSBRAIN_EXPORT int newsbrain_validate_image_url(const char* url) {
    if (url == nullptr) return 0;
    try {
        return newsbrain::img::SmartImageEngine::instance().isValidImageUrl(url) ? 1 : 0;
    } catch (...) {
        return 0;
    }
}

NEWSBRAIN_EXPORT const char* newsbrain_get_image_diagnostics(const char* article_id_or_url) {
    if (article_id_or_url == nullptr) return duplicateString("[]");
    try {
        return duplicateString(newsbrain::img::SmartImageEngine::instance().diagnosticsForArticle(article_id_or_url).dump());
    } catch (...) {
        return duplicateString("[]");
    }
}

NEWSBRAIN_EXPORT void newsbrain_clear_image_cache() {
    try {
        newsbrain::img::SmartImageEngine::instance().clearCache();
    } catch (...) {}
}

NEWSBRAIN_EXPORT const char* newsbrain_process_article_json(const char* request_json) {
    if (request_json == nullptr || request_json[0] == '\0') {
        newsbrain::NewsProcessingResult err;
        err.success = false;
        err.errors.push_back("empty_request_json");
        return duplicateString(err.toJson().dump());
    }
    try {
        nlohmann::json parsed = nlohmann::json::parse(request_json);
        if (!parsed.is_object()) {
            newsbrain::NewsProcessingResult err;
            err.success = false;
            err.errors.push_back("request_json_must_be_object");
            return duplicateString(err.toJson().dump());
        }
        newsbrain::NewsProcessingRequest req = newsbrain::NewsProcessingRequest::fromJson(parsed);
        newsbrain::NewsBrainProcessor processor;
        newsbrain::NewsProcessingResult res = processor.process(req);
        return duplicateString(res.toJson().dump());
    } catch (const std::exception& e) {
        newsbrain::NewsProcessingResult err;
        err.success = false;
        err.errors.push_back(std::string("invalid_request_json: ") + e.what());
        return duplicateString(err.toJson().dump());
    } catch (...) {
        newsbrain::NewsProcessingResult err;
        err.success = false;
        err.errors.push_back("unknown_error_in_process_article_json");
        return duplicateString(err.toJson().dump());
    }
}

NEWSBRAIN_EXPORT const char* newsbrain_search_images(
    const char* query,
    int32_t max_images,
    const char* language_hint
) {
    if (query == nullptr || query[0] == '\0') {
        return duplicateString("[]");
    }
    try {
        newsbrain::img::ImageSearchManager searchMgr;
        int maxImg = max_images > 0 ? max_images : 10;
        std::string lang = language_hint ? language_hint : "en";
        auto candidates = searchMgr.searchAllProviders(query, maxImg);
        nlohmann::json arr = nlohmann::json::array();
        for (const auto& c : candidates) {
            arr.push_back(c.toJson());
        }
        return duplicateString(arr.dump());
    } catch (const std::exception& e) {
        return duplicateString("{\"error\":\"" + std::string(e.what()) + "\"}");
    } catch (...) {
        return duplicateString("[]");
    }
}

NEWSBRAIN_EXPORT void newsbrain_updater_init(const char* config_json) {
    try {
        newsbrain::Updater::instance().initialize(config_json ? config_json : "{}");
    } catch (...) {}
}

NEWSBRAIN_EXPORT void newsbrain_updater_start() {
    try {
        newsbrain::Updater::instance().start();
    } catch (...) {}
}

NEWSBRAIN_EXPORT void newsbrain_updater_stop() {
    try {
        newsbrain::Updater::instance().stop();
    } catch (...) {}
}

NEWSBRAIN_EXPORT int32_t newsbrain_updater_synchronize() {
    try {
        return newsbrain::Updater::instance().synchronize() ? 1 : 0;
    } catch (...) {
        return 0;
    }
}

NEWSBRAIN_EXPORT void newsbrain_updater_set_interval(int32_t seconds) {
    try {
        newsbrain::Updater::instance().setSyncInterval(seconds);
    } catch (...) {}
}

NEWSBRAIN_EXPORT void newsbrain_updater_set_network_state(int32_t is_online, int32_t is_wifi) {
    try {
        newsbrain::Updater::instance().setNetworkState(is_online != 0, is_wifi != 0);
    } catch (...) {}
}

NEWSBRAIN_EXPORT void newsbrain_updater_set_wifi_only(int32_t wifi_only) {
    try {
        newsbrain::Updater::instance().setWifiOnly(wifi_only != 0);
    } catch (...) {}
}

NEWSBRAIN_EXPORT int32_t newsbrain_updater_is_running() {
    try {
        return newsbrain::Updater::instance().isRunning() ? 1 : 0;
    } catch (...) {
        return 0;
    }
}

NEWSBRAIN_EXPORT int32_t newsbrain_updater_get_pending_count() {
    try {
        return newsbrain::Updater::instance().getPendingNewsCount();
    } catch (...) {
        return 0;
    }
}

NEWSBRAIN_EXPORT const char* newsbrain_updater_consume_pending_json() {
    try {
        return duplicateString(newsbrain::Updater::instance().consumePendingJson());
    } catch (...) {
        return duplicateString("{\"articles\":[],\"deletions\":[],\"staged_cursor\":\"\",\"staged_sync_ms\":0}");
    }
}

NEWSBRAIN_EXPORT void newsbrain_updater_commit_cursor(const char* cursor, int64_t sync_ms) {
    try {
        newsbrain::Updater::instance().commitCursor(cursor ? cursor : "", sync_ms);
    } catch (...) {}
}

NEWSBRAIN_EXPORT const char* newsbrain_updater_get_status_json() {
    try {
        return duplicateString(newsbrain::Updater::instance().getStatusJson());
    } catch (...) {
        return duplicateString("{\"running\":false,\"error\":\"status_failed\"}");
    }
}

} // extern "C"
