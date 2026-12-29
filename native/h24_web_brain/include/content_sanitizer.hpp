#ifndef NEWSBRAIN_CONTENT_SANITIZER_HPP
#define NEWSBRAIN_CONTENT_SANITIZER_HPP

#include <algorithm>
#include <cctype>
#include <regex>
#include <string>
#include <vector>

namespace newsbrain {
namespace sanitizer {

inline std::string trimWhitespace(const std::string& s) {
    const auto first = s.find_first_not_of(" \t\r\n\f\v");
    if (first == std::string::npos) return {};
    const auto last = s.find_last_not_of(" \t\r\n\f\v");
    return s.substr(first, last - first + 1);
}

inline std::string collapseSpaces(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    bool inSpace = false;
    for (unsigned char c : s) {
        if (std::isspace(c)) {
            if (!inSpace) {
                out.push_back(' ');
                inSpace = true;
            }
        } else {
            out.push_back(static_cast<char>(c));
            inSpace = false;
        }
    }
    return trimWhitespace(out);
}

inline std::string toLowerAsciiCopy(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return out;
}

inline bool hasSentencePunctuation(const std::string& s) {
    if (s.find('.') != std::string::npos ||
        s.find('!') != std::string::npos ||
        s.find('?') != std::string::npos ||
        s.find("\xD8\x9F") != std::string::npos || // ؟
        s.find("\xD8\x8C") != std::string::npos || // ،
        s.find("\xD8\x9B") != std::string::npos || // ؛
        s.find("\xE2\x80\xA6") != std::string::npos) { // …
        return true;
    }
    return false;
}

inline bool looksLikeJsOrCodeFragment(const std::string& text) {
    if (text.empty()) return false;
    std::string lower = toLowerAsciiCopy(text);

    // High-confidence inline JS / analytics tracking signatures.
    static const char* kJsSignatures[] = {
        "fbq(", "gtag(", "datalayer.push", "trackviewcontent(",
        "window.addeventlistener", "document.queryselector",
        "document.getelementbyid", "document.createelement",
        "function(", "xmlhttprequest", "navigator.useragent"
    };
    for (const char* sig : kJsSignatures) {
        if (lower.find(sig) != std::string::npos) return true;
    }

    // `function <name>(` pattern
    static const std::regex kFuncDecl(
        R"(\bfunction\s+[A-Za-z_$][A-Za-z0-9_$]*\s*\()",
        std::regex_constants::icase);
    if (std::regex_search(text, kFuncDecl)) return true;

    // JS `if ( ... in window )` / `typeof window`
    static const std::regex kWindowCheck(
        R"(\b(?:in\s+window|typeof\s+window|window\.[A-Za-z_$]+)\b)",
        std::regex_constants::icase);
    if (std::regex_search(text, kWindowCheck) &&
        (text.find('{') != std::string::npos || text.find('}') != std::string::npos)) {
        return true;
    }

    // Unicode escape sequences typical of serialized JS payloads (`\u0627`).
    static const std::regex kUnicodeEscape(R"(\\u[0-9a-fA-F]{4})");
    auto escBegin = std::sregex_iterator(text.begin(), text.end(), kUnicodeEscape);
    auto escEnd = std::sregex_iterator();
    if (std::distance(escBegin, escEnd) >= 2) {
        return true;
    }

    return false;
}

// Removes trailing/inline JavaScript function blocks or tracking payloads
// starting from a clear JS marker (e.g., `function trackViewContent(){ ... }`).
inline std::string stripInlineScripts(const std::string& input) {
    std::string out = input;

    // Remove <script>...</script>, <style>...</style>, <noscript>...</noscript> if present.
    static const std::regex kScriptBlock(
        R"(<(script|style|noscript|iframe)\b[\s\S]*?</\1>)",
        std::regex_constants::icase);
    out = std::regex_replace(out, kScriptBlock, " ");

    // Locate the earliest high-confidence JS statement start.
    static const std::regex kJsStart(
        R"((\bfunction\s+[A-Za-z_$][A-Za-z0-9_$]*\s*\(|\bfunction\s*\([^)]*\)\s*\{|\b(?:fbq|gtag)\s*\(|\bdataLayer\s*\.\s*push\s*\(|\b(?:var|let|const)\s+[A-Za-z_$][A-Za-z0-9_$]*\s*=\s*(?:document|window|function|\{|\[)|\bwindow\s*\.\s*addEventListener\s*\(|\bdocument\s*\.\s*(?:querySelector|getElementById|write)\s*\())",
        std::regex_constants::icase);

    std::smatch match;
    if (std::regex_search(out, match, kJsStart)) {
        // Truncate from the start of the JS snippet onward; preserve any real
        // journalism that appeared before it.
        size_t pos = static_cast<size_t>(match.position());
        out = out.substr(0, pos);
    }

    return collapseSpaces(out);
}

// Strips publisher social-follow / promotional CTAs (Arabic, English, French)
// without stripping unrelated editorial prose that happens to mention a social
// network name.
// Sets outStrippedCta = true if at least one CTA phrase was removed.
inline std::string stripSocialCtas(const std::string& input, bool& outStrippedCta, size_t& outFirstCtaPos) {
    outStrippedCta = false;
    outFirstCtaPos = std::string::npos;
    std::string out = input;

    // UTF-8 safe Arabic social-follow CTA stripper (avoids std::regex byte-class bugs on 0xD8 bytes).
    static const char* kArabicFollowVerbs[] = {
        "تابعوا", "تابعنا", "تابعونا", "اشتركوا", "انضموا"
    };
    static const char* kSocialPlatformsLower[] = {
        "whatsapp", "telegram", "facebook", "twitter", "instagram", "youtube",
        "google news", "واتساب", "تليجرام", "تيليجرام", "تلغرام",
        "فيسبوك", "تويتر", "إنستغرام", "انستغرام", "يوتيوب"
    };

    auto stripArabicFollowCtas = [&](std::string& text) {
        size_t searchFrom = 0;
        while (searchFrom < text.size()) {
            size_t earliest = std::string::npos;
            for (const char* verb : kArabicFollowVerbs) {
                size_t p = text.find(verb, searchFrom);
                if (p != std::string::npos && (earliest == std::string::npos || p < earliest)) {
                    earliest = p;
                }
            }
            if (earliest == std::string::npos) break;

            // Search up to 180 bytes forward, stopping at sentence boundaries.
            size_t windowEnd = std::min(text.size(), earliest + 180);
            for (size_t k = earliest; k < windowEnd; ++k) {
                if (text[k] == '.' || text[k] == '!' || text[k] == '?' || text[k] == '\n') {
                    windowEnd = k;
                    break;
                }
                if (k + 1 < windowEnd &&
                    static_cast<unsigned char>(text[k]) == 0xD8 &&
                    static_cast<unsigned char>(text[k + 1]) == 0x9F) { // ؟
                    windowEnd = k;
                    break;
                }
            }

            std::string sliceLower = toLowerAsciiCopy(text.substr(earliest, windowEnd - earliest));
            size_t matchEnd = std::string::npos;
            for (const char* plat : kSocialPlatformsLower) {
                size_t p = sliceLower.find(plat);
                if (p != std::string::npos) {
                    size_t end = p + std::char_traits<char>::length(plat);
                    if (matchEnd == std::string::npos || end < matchEnd) {
                        matchEnd = end;
                    }
                }
            }

            if (matchEnd != std::string::npos) {
                outStrippedCta = true;
                if (outFirstCtaPos == std::string::npos || earliest < outFirstCtaPos) {
                    outFirstCtaPos = earliest;
                }
                text.replace(earliest, matchEnd, " ");
                searchFrom = earliest;
            } else {
                searchFrom = earliest + 1;
            }
        }
    };

    stripArabicFollowCtas(out);

    static const std::regex kEnglishFollowCta(
        R"(\b(?:follow\s+us\s+on|join\s+us\s+on|subscribe\s+to\s+our|get\s+the\s+latest\s+news\s+on)\b[^.!?\n]{0,120}(?:WhatsApp|Telegram|Facebook|Twitter|Instagram|YouTube|Google\s*News|X\b)[^.!?\n]{0,60}[.!?]?)",
        std::regex_constants::icase);

    static const std::regex kFrenchFollowCta(
        R"(\b(?:suivez-nous\s+sur|rejoignez-nous\s+sur|abonnez-vous\s+(?:à|a)\s+notre)\b[^.!?\n]{0,120}(?:WhatsApp|Telegram|Facebook|Twitter|Instagram|YouTube|Google\s*News)[^.!?\n]{0,60}[.!?]?)",
        std::regex_constants::icase);

    std::smatch m;
    for (const auto* re : { &kEnglishFollowCta, &kFrenchFollowCta }) {
        if (std::regex_search(out, m, *re)) {
            outStrippedCta = true;
            size_t pos = static_cast<size_t>(m.position());
            if (outFirstCtaPos == std::string::npos || pos < outFirstCtaPos) {
                outFirstCtaPos = pos;
            }
            out = std::regex_replace(out, *re, " ");
        }
    }

    return collapseSpaces(out);
}

// Sanitizes a single extracted paragraph or text block.
// Returns an empty string if the block is pure boilerplate, JS/code, or a
// trailing keyword/tag dump attached to social CTAs.
inline std::string sanitizeParagraphText(const std::string& raw) {
    if (raw.empty()) return {};

    // 1. Strip any inline script / style / tracking JS payload.
    std::string cleaned = stripInlineScripts(raw);
    if (cleaned.empty()) return {};

    // 2. Strip social-follow CTAs (Arabic / English / French).
    bool strippedCta = false;
    size_t firstCtaPos = std::string::npos;
    cleaned = stripSocialCtas(cleaned, strippedCta, firstCtaPos);
    if (cleaned.empty()) return {};

    // 3. If the remaining text still looks like raw JS/code or serialized
    // unicode-escaped payloads, reject the whole paragraph.
    if (looksLikeJsOrCodeFragment(cleaned)) {
        return {};
    }

    // 4. If a social CTA was stripped and what remains is a short/unpunctuated
    // fragment (e.g. a trailing tag/keyword cloud like
    // "إيبسويتش تاون الدوري الإنجليزي برينتفورد سوني ألوكو"), drop it.
    if (strippedCta && !hasSentencePunctuation(cleaned) && cleaned.size() < 260) {
        return {};
    }

    // 5. Reject bare single-word/separator remnants left after stripping.
    if (cleaned.size() < 12 && !hasSentencePunctuation(cleaned)) {
        return {};
    }

    return cleaned;
}

} // namespace sanitizer
} // namespace newsbrain

#endif // NEWSBRAIN_CONTENT_SANITIZER_HPP
