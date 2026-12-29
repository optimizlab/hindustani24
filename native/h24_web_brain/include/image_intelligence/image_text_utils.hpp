#ifndef NEWSBRAIN_IMAGE_TEXT_UTILS_HPP
#define NEWSBRAIN_IMAGE_TEXT_UTILS_HPP

#include <algorithm>
#include <cctype>
#include <set>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>

namespace newsbrain::img {

namespace text {

inline std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

inline std::string toLowerAscii(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return out;
}

inline bool startsWith(const std::string& s, const std::string& prefix) {
    return s.size() >= prefix.size() && s.compare(0, prefix.size(), prefix) == 0;
}

inline bool endsWith(const std::string& s, const std::string& suffix) {
    return s.size() >= suffix.size() && s.compare(s.size() - suffix.size(), suffix.size(), suffix) == 0;
}

inline std::string replaceAll(std::string s, const std::string& from, const std::string& to) {
    if (from.empty()) return s;
    size_t pos = 0;
    while ((pos = s.find(from, pos)) != std::string::npos) {
        s.replace(pos, from.size(), to);
        pos += to.size();
    }
    return s;
}

inline std::string decodeHtmlEntities(const std::string& s) {
    std::string out = s;
    out = replaceAll(out, "&amp;", "&");
    out = replaceAll(out, "&quot;", "\"");
    out = replaceAll(out, "&#39;", "'");
    out = replaceAll(out, "&apos;", "'");
    out = replaceAll(out, "&lt;", "<");
    out = replaceAll(out, "&gt;", ">");
    out = replaceAll(out, "&nbsp;", " ");
    out = replaceAll(out, "&#x2F;", "/");
    out = replaceAll(out, "\\/", "/");
    return out;
}

inline std::string escapeHtmlAttr(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '"': out += "&quot;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            default: out += c; break;
        }
    }
    return out;
}

inline std::string urlEncode(const std::string& s) {
    static const char hex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(s.size() * 3);
    for (unsigned char c : s) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out.push_back(static_cast<char>(c));
        } else if (c == ' ') {
            out.push_back('+');
        } else {
            out.push_back('%');
            out.push_back(hex[(c >> 4) & 0xF]);
            out.push_back(hex[c & 0xF]);
        }
    }
    return out;
}

// Decode a single UTF-8 codepoint starting at pos; advances pos.
inline uint32_t nextUtf8(const std::string& s, size_t& pos) {
    if (pos >= s.size()) return 0;
    unsigned char b0 = static_cast<unsigned char>(s[pos]);
    if (b0 < 0x80) {
        ++pos;
        return b0;
    } else if ((b0 & 0xE0) == 0xC0 && pos + 1 < s.size()) {
        uint32_t cp = ((b0 & 0x1F) << 6) | (static_cast<unsigned char>(s[pos + 1]) & 0x3F);
        pos += 2;
        return cp;
    } else if ((b0 & 0xF0) == 0xE0 && pos + 2 < s.size()) {
        uint32_t cp = ((b0 & 0x0F) << 12) |
                      ((static_cast<unsigned char>(s[pos + 1]) & 0x3F) << 6) |
                      (static_cast<unsigned char>(s[pos + 2]) & 0x3F);
        pos += 3;
        return cp;
    } else if ((b0 & 0xF8) == 0xF0 && pos + 3 < s.size()) {
        uint32_t cp = ((b0 & 0x07) << 18) |
                      ((static_cast<unsigned char>(s[pos + 1]) & 0x3F) << 12) |
                      ((static_cast<unsigned char>(s[pos + 2]) & 0x3F) << 6) |
                      (static_cast<unsigned char>(s[pos + 3]) & 0x3F);
        pos += 4;
        return cp;
    }
    ++pos;
    return 0;
}

inline void appendUtf8(std::string& out, uint32_t cp) {
    if (cp < 0x80) {
        out.push_back(static_cast<char>(cp));
    } else if (cp < 0x800) {
        out.push_back(static_cast<char>(0xC0 | (cp >> 6)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp < 0x10000) {
        out.push_back(static_cast<char>(0xE0 | (cp >> 12)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    } else if (cp <= 0x10FFFF) {
        out.push_back(static_cast<char>(0xF0 | (cp >> 18)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 12) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | ((cp >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (cp & 0x3F)));
    }
}

// Normalize Arabic (strip diacritics & tatweel, unify alef/yaa/taa marbuta) and lowercase ASCII/Latin.
inline std::string normalizeMultilingual(const std::string& input) {
    std::string out;
    out.reserve(input.size());
    size_t pos = 0;
    while (pos < input.size()) {
        uint32_t cp = nextUtf8(input, pos);
        if (cp == 0) continue;
        // Strip Arabic diacritics & tatweel
        if ((cp >= 0x064B && cp <= 0x065F) || cp == 0x0670 || cp == 0x0640) continue;
        // Unify alef variants
        if (cp == 0x0622 || cp == 0x0623 || cp == 0x0625 || cp == 0x0671) cp = 0x0627;
        // Unify yaa / alef maqsura
        if (cp == 0x0649) cp = 0x064A;
        // Unify taa marbuta
        if (cp == 0x0629) cp = 0x0647;
        // Lowercase ASCII
        if (cp >= 'A' && cp <= 'Z') cp += 32;
        // Basic Latin-1 accented lowercase
        if (cp >= 0x00C0 && cp <= 0x00D6) cp += 32;
        if (cp >= 0x00D8 && cp <= 0x00DE) cp += 32;
        appendUtf8(out, cp);
    }
    return out;
}

inline bool isWordCodepoint(uint32_t cp) {
    if (cp >= 'a' && cp <= 'z') return true;
    if (cp >= 'A' && cp <= 'Z') return true;
    if (cp >= '0' && cp <= '9') return true;
    if (cp >= 0x00C0 && cp <= 0x024F) return true; // Latin extended
    if (cp >= 0x0400 && cp <= 0x04FF) return true; // Cyrillic
    if (cp >= 0x0600 && cp <= 0x06FF) return true; // Arabic
    if (cp >= 0x0750 && cp <= 0x077F) return true; // Arabic supplement
    if (cp >= 0x08A0 && cp <= 0x08FF) return true; // Arabic extended-A
    if (cp >= 0x4E00 && cp <= 0x9FFF) return true; // CJK
    return false;
}

inline const std::unordered_set<std::string>& stopWords() {
    static const std::unordered_set<std::string> sw = {
        // English
        "the","and","for","with","that","this","these","those","from","was","were",
        "are","is","be","been","being","have","has","had","not","but","into","about",
        "after","before","over","under","will","would","could","should","they","them",
        "their","than","then","when","where","which","while","also","more","most",
        "some","such","only","just","very","can","may","might","must","its","his",
        "her","our","your","you","she","he","who","what","how","why","all","any",
        "each","other","said","says","according","news","report","reports","reported",
        "latest","new","update","updates","world","today","week","year","years","day",
        "days","one","two","three","told","amid","against","between","during","through",
        "without","within","since","until","out","off","now","still","http","https",
        "www","com","org","net","jpg","jpeg","png","webp","html","php","amp",
        // French
        "les","des","une","pour","que","qui","dans","avec","sur","par","plus","cette",
        "son","ses","aux","mais","est","sont","ont","etre","comme","leur","leurs",
        "nous","vous","ils","elles","elle","entre","apres","avant","depuis","selon",
        "aussi","tres","deux","trois","tout","tous","toute","toutes","faire","fait",
        "etait","etaient","ete","actualite","actualites","info","infos","nouveau",
        "nouvelle","monde","jour","jours","annee","annees","contre","sans","dont",
        "alors","ainsi","cela","celui","celle","ceux","celles","dans","chez",
        // Spanish
        "los","las","del","una","por","con","para","que","como","mas","pero","sus",
        "fue","son","esta","este","entre","desde","hasta","sobre","todo","todos",
        "ahora","muy","tambien","cuando","donde","han","hay","sin","era",
        // Turkish
        "bir","ve","ile","icin","olarak","daha","gibi","kadar","sonra","once","bu",
        "su","o","da","de","ki","veya","ama","fakat","ancak","olan","oldu","var",
        // Arabic (normalized)
        "من","في","علي","الي","عن","مع","هذا","هذه","ذلك","تلك","هولاء","ان","انه",
        "انها","كان","كانت","كانوا","يكون","تكون","التي","الذي","الذين","بين","بعد",
        "قبل","خلال","كما","حيث","منذ","حتي","لكن","او","ثم","قد","لقد","كل","بعض",
        "غير","عبر","لدي","عند","ضد","نحو","دون","فقط","ايضا","كذلك","حول","اليوم",
        "امس","غدا","قال","قالت","وقال","وقالت","اكد","اكدت","واكد","اضاف","واضاف",
        "اوضح","واوضح","اشار","واشار","ذكر","وذكر","وفق","وفقا","بحسب","طبقا","مما",
        "لما","ولم","لم","لن","لا","ما","هو","هي","هم","هن","نحن","انا","انت","امام",
        "بشان","بشكل","اذ","اذا","فان","وان","وانه","وانها","والتي","والذي","الماضي",
        "الحالي","الجديد","الجديده","كبيره","كبير","عدد","مثل","بينما","عندما","الا",
        "سوي","نفس","جميع","كافه","اي","خاصه","جدا","اكثر","اقل","اكبر","اول","اخر",
        "الاولي","الثانيه","المقبل","المقبله","العام","عام","يوم","ايام","شهر","سنه"
    };
    return sw;
}

inline std::vector<std::string> tokenize(const std::string& input, bool removeStopWords = true) {
    std::string norm = normalizeMultilingual(input);
    std::vector<std::string> tokens;
    std::string current;
    size_t pos = 0;
    const auto& sw = stopWords();
    while (pos < norm.size()) {
        size_t before = pos;
        uint32_t cp = nextUtf8(norm, pos);
        if (isWordCodepoint(cp)) {
            current.append(norm, before, pos - before);
        } else {
            if (!current.empty()) {
                if (current.size() >= 2 && (!removeStopWords || sw.find(current) == sw.end())) {
                    tokens.push_back(current);
                }
                current.clear();
            }
        }
    }
    if (!current.empty()) {
        if (current.size() >= 2 && (!removeStopWords || sw.find(current) == sw.end())) {
            tokens.push_back(current);
        }
    }
    return tokens;
}

inline std::vector<std::string> stripHtmlTags(const std::string& html, std::vector<std::string>* outParagraphs = nullptr) {
    std::vector<std::string> result;
    // Basic tag stripping that preserves paragraph breaks
    std::string cleaned;
    cleaned.reserve(html.size());
    bool inTag = false;
    bool inScriptOrStyle = false;
    std::string tagBuf;
    for (size_t i = 0; i < html.size(); ++i) {
        char c = html[i];
        if (c == '<') {
            inTag = true;
            tagBuf.clear();
            continue;
        }
        if (inTag) {
            if (c == '>') {
                inTag = false;
                std::string tl = toLowerAscii(trim(tagBuf));
                if (startsWith(tl, "script") || startsWith(tl, "style") || startsWith(tl, "noscript")) {
                    inScriptOrStyle = true;
                } else if (startsWith(tl, "/script") || startsWith(tl, "/style") || startsWith(tl, "/noscript")) {
                    inScriptOrStyle = false;
                } else if (startsWith(tl, "/p") || startsWith(tl, "p ") || tl == "p" ||
                           startsWith(tl, "br") || startsWith(tl, "/div") ||
                           startsWith(tl, "/h") || startsWith(tl, "/li") ||
                           startsWith(tl, "/blockquote") || startsWith(tl, "/article")) {
                    cleaned += "\n\n";
                }
            } else {
                tagBuf.push_back(c);
            }
            continue;
        }
        if (!inScriptOrStyle) {
            cleaned.push_back(c);
        }
    }
    cleaned = decodeHtmlEntities(cleaned);

    // Split on blank lines
    std::string cur;
    for (size_t i = 0; i < cleaned.size(); ++i) {
        if (cleaned[i] == '\r') continue;
        if (cleaned[i] == '\n') {
            if (i + 1 < cleaned.size() && cleaned[i + 1] == '\n') {
                std::string p = trim(cur);
                if (!p.empty()) result.push_back(p);
                cur.clear();
                while (i + 1 < cleaned.size() && cleaned[i + 1] == '\n') ++i;
            } else {
                cur.push_back(' ');
            }
        } else {
            cur.push_back(cleaned[i]);
        }
    }
    std::string tail = trim(cur);
    if (!tail.empty()) result.push_back(tail);

    if (outParagraphs) *outParagraphs = result;
    return result;
}

inline std::string resolveUrl(const std::string& raw, const std::string& pageUrl) {
    std::string val = trim(decodeHtmlEntities(raw));
    if (val.empty()) return "";
    if (startsWith(val, "//")) return "https:" + val;
    if (startsWith(val, "http://") || startsWith(val, "https://")) return val;
    if (startsWith(val, "data:")) return "";

    if (pageUrl.empty()) return val;
    size_t schemeEnd = pageUrl.find("://");
    if (schemeEnd == std::string::npos) return val;
    size_t hostStart = schemeEnd + 3;
    size_t pathStart = pageUrl.find('/', hostStart);
    std::string origin = (pathStart == std::string::npos) ? pageUrl : pageUrl.substr(0, pathStart);
    if (startsWith(val, "/")) {
        return origin + val;
    }
    size_t lastSlash = pageUrl.rfind('/');
    if (lastSlash != std::string::npos && lastSlash > hostStart) {
        return pageUrl.substr(0, lastSlash + 1) + val;
    }
    return origin + "/" + val;
}

inline bool isBlacklistedImageUrl(const std::string& url) {
    std::string lower = toLowerAscii(trim(url));
    if (!startsWith(lower, "http://") && !startsWith(lower, "https://")) return true;
    if (startsWith(lower, "data:")) return true;
    if (lower.size() < 15) return true;

    static const char* blacklistTerms[] = {
        "placeholder", "default", "spinner", "loading", "1x1", "pixel",
        "thumb_small", ".svg", "favicon", "profile-pic", "coat-of-arms",
        "watermark", "badge", "microsite", "ad-banner", "ad_banner",
        "broken_image", "placehold.co", "facebook.com/tr", "doubleclick",
        "googlesyndication", "social-icon", "share-button", "share-btn",
        "bing.com/sa/simg", "og-image-default", "default-og", "site-logo",
        "header-logo", "sprite", "avatar-default", "blank.gif", "spacer.gif",
        // Generic Unsplash stock photos previously injected
        "photo-1529107386315-e1a2f48d54d6", "photo-1611974789855-9c2a0a7236a3",
        "photo-1518770660439-4636190af475", "photo-1461896836934-ffe607ba8211",
        "photo-1505751172876-fa1923c5c528", "photo-1507679799987-c73779587ccf",
        "photo-1451187580459-43490279c0fa", "photo-1513364776144-60967b0f800f",
        "photo-1504711434969-e33886168f5c", "photo-1533561797506-022eacd4f4e8",
        "photo-1573496359142-b8d87734a5a2"
    };
    for (const auto* term : blacklistTerms) {
        if (lower.find(term) != std::string::npos) return true;
    }

    static const char* badPathSegments[] = {
        "/assets/icons/", "/images/logos/", "/static/icons/",
        "/advertising/", "/ads/", "/banners/", "/tracking/"
    };
    for (const auto* seg : badPathSegments) {
        if (lower.find(seg) != std::string::npos) return true;
    }

    // Strip query string before checking extension
    std::string pathOnly = lower;
    size_t qPos = pathOnly.find('?');
    if (qPos != std::string::npos) pathOnly = pathOnly.substr(0, qPos);

    static const char* badExtensions[] = {
        ".css", ".js", ".json", ".xml", ".pdf", ".zip", ".exe", ".dll",
        ".apk", ".bin", ".woff", ".woff2", ".ttf", ".eot", ".otf",
        ".mp3", ".mp4", ".webm", ".svg", ".ico"
    };
    for (const auto* ext : badExtensions) {
        if (endsWith(pathOnly, ext)) return true;
    }
    return false;
}

inline bool containsUnrelatedAiTerm(const std::string& candidateText, const std::string& contextText) {
    std::string cLower = toLowerAscii(candidateText);
    std::string ctxLower = toLowerAscii(contextText);
    static const char* terms[] = {
        "openai", "chatgpt", "gpt-", "gpt ", "dall-e", "dalle", "midjourney",
        "stable diffusion", "artificial intelligence", " ai ", "llm",
        "generative ai", "machine learning model", "neural network"
    };
    bool candidateHasAi = false;
    bool contextHasAi = false;
    for (const auto* t : terms) {
        if (cLower.find(t) != std::string::npos) candidateHasAi = true;
        if (ctxLower.find(t) != std::string::npos) contextHasAi = true;
    }
    return candidateHasAi && !contextHasAi;
}

inline std::string canonicalizeImageUrl(const std::string& url) {
    std::string out = toLowerAscii(trim(url));
    size_t hashPos = out.find('#');
    if (hashPos != std::string::npos) out = out.substr(0, hashPos);
    size_t qPos = out.find('?');
    if (qPos != std::string::npos) out = out.substr(0, qPos);
    // Normalize http -> https for comparison
    if (startsWith(out, "http://")) out = "https://" + out.substr(7);
    return out;
}

inline std::string truncateUtf8(const std::string& s, size_t maxBytes) {
    if (s.size() <= maxBytes) return s;
    size_t end = maxBytes;
    // Do not split inside a UTF-8 continuation byte (10xxxxxx)
    while (end > 0 && (static_cast<unsigned char>(s[end]) & 0xC0) == 0x80) --end;
    return trim(s.substr(0, end));
}

} // namespace text

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_TEXT_UTILS_HPP
