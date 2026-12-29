#include "../../include/image_intelligence/image_search_manager.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include "../../include/http_fetcher.h"
#include "../../../yalla_engine/nlohmann/json.hpp"
#include <algorithm>
#include <regex>

namespace newsbrain::img {

ImageSearchManager::ImageSearchManager(const SearchProviderConfig& config)
    : config_(config) {}

std::string ImageSearchManager::httpGet(const std::string& url) const {
    if (url.empty()) return "";
    try {
        return newsbrain::HttpFetcher::instance().fetch(url);
    } catch (...) {
        return "";
    }
}

static std::string extractAttr(const std::string& tag, const std::string& attrName) {
    std::string lowerTag = text::toLowerAscii(tag);
    std::string needle = text::toLowerAscii(attrName) + "=";
    size_t pos = lowerTag.find(needle);
    if (pos == std::string::npos) return "";
    pos += needle.size();
    while (pos < tag.size() && std::isspace(static_cast<unsigned char>(tag[pos]))) ++pos;
    if (pos >= tag.size()) return "";
    char quote = tag[pos];
    if (quote == '"' || quote == '\'') {
        ++pos;
        size_t end = tag.find(quote, pos);
        if (end == std::string::npos) return "";
        return text::decodeHtmlEntities(tag.substr(pos, end - pos));
    }
    size_t end = pos;
    while (end < tag.size() && !std::isspace(static_cast<unsigned char>(tag[end])) && tag[end] != '>') ++end;
    return text::decodeHtmlEntities(tag.substr(pos, end - pos));
}

std::vector<ImageCandidate> ImageSearchManager::extractEmbeddedImages(
    const std::string& html,
    const std::string& pageUrl) const {
    std::vector<ImageCandidate> out;
    if (!config_.useEmbedded || html.empty()) return out;

    size_t pos = 0;
    while (out.size() < 20) {
        size_t start = html.find("<img", pos);
        if (start == std::string::npos) {
            start = html.find("<IMG", pos);
            if (start == std::string::npos) break;
        }
        size_t end = html.find('>', start);
        if (end == std::string::npos) break;
        std::string tag = html.substr(start, end - start + 1);
        pos = end + 1;

        std::string src = extractAttr(tag, "data-src");
        if (src.empty()) src = extractAttr(tag, "data-lazy-src");
        if (src.empty()) src = extractAttr(tag, "src");
        src = text::resolveUrl(src, pageUrl);
        if (src.empty() || text::isBlacklistedImageUrl(src)) continue;

        ImageCandidate c;
        c.url = src;
        c.alt = extractAttr(tag, "alt");
        c.title = extractAttr(tag, "title");
        c.provider = "embedded";
        c.sourcePageUrl = pageUrl;
        c.isEmbedded = true;

        std::string wStr = extractAttr(tag, "width");
        std::string hStr = extractAttr(tag, "height");
        try { if (!wStr.empty()) c.width = std::stoi(wStr); } catch (...) {}
        try { if (!hStr.empty()) c.height = std::stoi(hStr); } catch (...) {}
        if ((c.width > 0 && c.width < 200) || (c.height > 0 && c.height < 150)) continue;

        out.push_back(std::move(c));
    }
    return out;
}

std::vector<ImageCandidate> ImageSearchManager::extractSourceMetaImages(
    const std::string& html,
    const std::string& pageUrl) const {
    std::vector<ImageCandidate> out;
    if (!config_.useSourceMeta || html.empty()) return out;

    size_t pos = 0;
    while (pos < html.size()) {
        size_t start = html.find("<meta", pos);
        if (start == std::string::npos) break;
        size_t end = html.find('>', start);
        if (end == std::string::npos) break;
        std::string tag = html.substr(start, end - start + 1);
        pos = end + 1;

        std::string prop = text::toLowerAscii(extractAttr(tag, "property"));
        std::string name = text::toLowerAscii(extractAttr(tag, "name"));
        if (prop == "og:image" || prop == "og:image:secure_url" || name == "twitter:image" || name == "twitter:image:src") {
            std::string content = text::resolveUrl(extractAttr(tag, "content"), pageUrl);
            if (!content.empty() && !text::isBlacklistedImageUrl(content)) {
                ImageCandidate c;
                c.url = content;
                c.provider = "source_meta";
                c.sourcePageUrl = pageUrl;
                c.isEmbedded = true;
                c.isLead = true;
                out.push_back(std::move(c));
            }
        }
    }
    return out;
}

std::vector<ImageCandidate> ImageSearchManager::fetchSourceMetaFromUrl(const std::string& pageUrl) const {
    if (!config_.useSourceMeta || pageUrl.empty()) return {};
    std::string html = httpGet(pageUrl);
    if (html.empty()) return {};
    return extractSourceMetaImages(html, pageUrl);
}

std::vector<ImageCandidate> ImageSearchManager::searchWikimediaCommons(const std::string& query, int maxImages) const {
    std::vector<ImageCandidate> out;
    if (!config_.useWikimediaCommons || query.empty()) return out;

    std::string url = "https://commons.wikimedia.org/w/api.php?action=query&format=json&generator=search"
                      "&gsrnamespace=6&gsrlimit=" + std::to_string(std::max(1, maxImages)) +
                      "&gsrsearch=" + text::urlEncode(query + " filetype:bitmap") +
                      "&prop=imageinfo&iiprop=url|size|extmetadata&iiurlwidth=1024";
    std::string body = httpGet(url);
    if (body.empty()) return out;

    try {
        auto j = nlohmann::json::parse(body);
        if (!j.contains("query") || !j["query"].contains("pages")) return out;
        for (auto& [k, page] : j["query"]["pages"].items()) {
            if (!page.contains("imageinfo") || !page["imageinfo"].is_array() || page["imageinfo"].empty()) continue;
            const auto& info = page["imageinfo"][0];
            std::string imgUrl = info.value("thumburl", info.value("url", ""));
            if (imgUrl.empty() || text::isBlacklistedImageUrl(imgUrl)) continue;
            ImageCandidate c;
            c.url = imgUrl;
            c.title = page.value("title", "");
            c.width = info.value("thumbwidth", info.value("width", 0));
            c.height = info.value("thumbheight", info.value("height", 0));
            c.provider = "wikimedia";
            if (info.contains("extmetadata") && info["extmetadata"].contains("ImageDescription")) {
                c.caption = info["extmetadata"]["ImageDescription"].value("value", "");
            }
            out.push_back(std::move(c));
            if (static_cast<int>(out.size()) >= maxImages) break;
        }
    } catch (...) {}
    return out;
}

static bool containsArabicUtf8(const std::string& s) {
    for (size_t i = 0; i + 1 < s.size(); ++i) {
        unsigned char b0 = static_cast<unsigned char>(s[i]);
        // UTF-8 Arabic block U+0600..U+06FF starts with 0xD8..0xDB
        if (b0 >= 0xD8 && b0 <= 0xDB) return true;
    }
    return false;
}

std::vector<ImageCandidate> ImageSearchManager::searchWikipedia(const std::string& query, int maxImages) const {
    std::vector<ImageCandidate> out;
    if (!config_.useWikipedia || query.empty()) return out;
    // Never use en.wikipedia.org as a photo search engine.
    if (!containsArabicUtf8(query)) return out;

    const std::string host = "ar.wikipedia.org";
    std::string url = "https://" + host + "/w/api.php?action=query&format=json&generator=search"
                      "&gsrlimit=" + std::to_string(std::max(1, maxImages)) +
                      "&gsrsearch=" + text::urlEncode(query) +
                      "&prop=pageimages|extracts&piprop=thumbnail&pithumbsize=1024&exintro=1&explaintext=1&exchars=160";
    std::string body = httpGet(url);
    if (body.empty()) return out;

    try {
        auto j = nlohmann::json::parse(body);
        if (!j.contains("query") || !j["query"].contains("pages")) return out;
        for (auto& [k, page] : j["query"]["pages"].items()) {
            if (!page.contains("thumbnail")) continue;
            std::string imgUrl = page["thumbnail"].value("source", "");
            if (imgUrl.empty() || text::isBlacklistedImageUrl(imgUrl)) continue;
            ImageCandidate c;
            c.url = imgUrl;
            c.title = page.value("title", "");
            c.caption = page.value("extract", "");
            c.width = page["thumbnail"].value("width", 0);
            c.height = page["thumbnail"].value("height", 0);
            c.provider = "wikipedia";
            out.push_back(std::move(c));
            if (static_cast<int>(out.size()) >= maxImages) break;
        }
    } catch (...) {}
    return out;
}

std::vector<ImageCandidate> ImageSearchManager::searchBing(const std::string& query, int maxImages) const {
    std::vector<ImageCandidate> out;
    if (!config_.useBing || query.empty()) return out;

    const std::string market = containsArabicUtf8(query) ? "&setlang=ar&mkt=ar-SA" : "&setlang=en-US&cc=US";
    std::string url = "https://www.bing.com/images/search?q=" + text::urlEncode(query) + "&form=HDRSC2&first=1" + market;
    std::string html = httpGet(url);
    if (html.empty()) return out;

    // Extract murl values from Bing JSON metadata inside HTML
    static const std::regex murlRe(R"(&quot;murl&quot;:&quot;([^&]+)&quot;)");
    static const std::regex tRe(R"(&quot;t&quot;:&quot;([^&]+)&quot;)");
    auto begin = std::sregex_iterator(html.begin(), html.end(), murlRe);
    auto end = std::sregex_iterator();
    for (auto it = begin; it != end && static_cast<int>(out.size()) < maxImages; ++it) {
        std::string rawUrl = text::decodeHtmlEntities((*it)[1].str());
        if (text::isBlacklistedImageUrl(rawUrl)) continue;
        ImageCandidate c;
        c.url = rawUrl;
        c.provider = "bing";
        // Nearby title best-effort
        size_t pos = static_cast<size_t>(it->position());
        size_t windowEnd = std::min(html.size(), pos + 400);
        std::string window = html.substr(pos, windowEnd - pos);
        std::smatch tm;
        if (std::regex_search(window, tm, tRe)) {
            c.title = text::decodeHtmlEntities(tm[1].str());
        }
        out.push_back(std::move(c));
    }
    return out;
}

std::vector<ImageCandidate> ImageSearchManager::searchDuckDuckGo(const std::string& query, int maxImages) const {
    std::vector<ImageCandidate> out;
    if (!config_.useDuckDuckGo || query.empty()) return out;

    std::string initUrl = "https://duckduckgo.com/?q=" + text::urlEncode(query) + "&iax=images&ia=images";
    std::string initHtml = httpGet(initUrl);
    if (initHtml.empty()) return out;

    static const std::regex vqdRe(R"(vqd=['"]?([0-9-]+)['"]?)");
    std::smatch vm;
    if (!std::regex_search(initHtml, vm, vqdRe)) return out;
    std::string vqd = vm[1].str();

    const std::string ddgLang = containsArabicUtf8(query) ? "ar-sa" : "wt-wt";
    std::string apiUrl = "https://duckduckgo.com/i.js?l=" + ddgLang + "&o=json&q=" + text::urlEncode(query) + "&vqd=" + vqd;
    std::string body = httpGet(apiUrl);
    if (body.empty()) return out;

    try {
        auto j = nlohmann::json::parse(body);
        if (!j.contains("results") || !j["results"].is_array()) return out;
        for (const auto& item : j["results"]) {
            std::string imgUrl = item.value("image", "");
            if (imgUrl.empty() || text::isBlacklistedImageUrl(imgUrl)) continue;
            ImageCandidate c;
            c.url = imgUrl;
            c.title = item.value("title", "");
            c.sourcePageUrl = item.value("url", "");
            c.width = item.value("width", 0);
            c.height = item.value("height", 0);
            c.provider = "duckduckgo";
            out.push_back(std::move(c));
            if (static_cast<int>(out.size()) >= maxImages) break;
        }
    } catch (...) {}
    return out;
}

std::vector<ImageCandidate> ImageSearchManager::searchGoogle(const std::string& query, int maxImages) const {
    std::vector<ImageCandidate> out;
    if (!config_.useGoogle || query.empty()) return out;

    const std::string gLocale = containsArabicUtf8(query) ? "&hl=ar&gl=ma" : "&hl=en&gl=us";
    std::string url = "https://www.google.com/search?q=" + text::urlEncode(query) + "&tbm=isch" + gLocale;
    std::string html = httpGet(url);
    if (html.empty()) return out;

    static const std::regex urlRe(R"re(\["(https?://[^"]+\.(?:jpg|jpeg|png|webp)[^"]*)",[0-9]+,[0-9]+\])re", std::regex::icase);
    auto begin = std::sregex_iterator(html.begin(), html.end(), urlRe);
    auto end = std::sregex_iterator();
    for (auto it = begin; it != end && static_cast<int>(out.size()) < maxImages; ++it) {
        std::string rawUrl = text::decodeHtmlEntities((*it)[1].str());
        if (text::isBlacklistedImageUrl(rawUrl)) continue;
        ImageCandidate c;
        c.url = rawUrl;
        c.provider = "google";
        out.push_back(std::move(c));
    }
    return out;
}

std::vector<ImageCandidate> ImageSearchManager::searchAllProviders(const std::string& query, int maxImages) const {
    std::vector<ImageCandidate> combined;
    auto append = [&](std::vector<ImageCandidate> batch) {
        for (auto& c : batch) {
            combined.push_back(std::move(c));
        }
    };

    // Web image search providers only (never use wikipedia.org/wikimedia.org)
    append(searchBing(query, maxImages));
    if (static_cast<int>(combined.size()) < maxImages) {
        append(searchDuckDuckGo(query, maxImages));
    }
    if (static_cast<int>(combined.size()) < maxImages) {
        append(searchGoogle(query, maxImages));
    }

    if (static_cast<int>(combined.size()) > maxImages * 2) {
        combined.resize(static_cast<size_t>(maxImages * 2));
    }
    return combined;
}

} // namespace newsbrain::img
