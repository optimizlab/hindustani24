#include "../../include/image_intelligence/image_duplicate_detector.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <unordered_set>

namespace newsbrain::img {

std::string ImageDuplicateDetector::extractFilenameStem(const std::string& url) const {
    std::string canon = text::canonicalizeImageUrl(url);
    size_t slash = canon.rfind('/');
    std::string name = (slash == std::string::npos) ? canon : canon.substr(slash + 1);
    size_t dot = name.rfind('.');
    if (dot != std::string::npos && dot > 3) {
        name = name.substr(0, dot);
    }
    return name;
}

std::vector<ImageCandidate> ImageDuplicateDetector::deduplicate(const std::vector<ImageCandidate>& candidates) const {
    std::vector<ImageCandidate> out;
    std::unordered_set<std::string> seenCanon;
    std::unordered_set<std::string> seenStems;

    for (const auto& c : candidates) {
        std::string canon = text::canonicalizeImageUrl(c.url);
        if (!seenCanon.insert(canon).second) continue;

        std::string stem = extractFilenameStem(c.url);
        if (stem.size() >= 10 && !seenStems.insert(stem).second) continue;

        out.push_back(c);
    }
    return out;
}

DuplicateCheckResult ImageDuplicateDetector::checkAgainst(
    const ImageCandidate& candidate,
    const std::unordered_set<std::string>& usedCanonicalUrls,
    const std::unordered_set<std::string>& usedStems) const {
    DuplicateCheckResult res;
    std::string canon = text::canonicalizeImageUrl(candidate.url);
    if (usedCanonicalUrls.find(canon) != usedCanonicalUrls.end()) {
        res.isDuplicate = true;
        res.matchedUrl = canon;
        res.reason = "duplicate_canonical_url";
        return res;
    }

    std::string stem = extractFilenameStem(candidate.url);
    if (stem.size() >= 10 && usedStems.find(stem) != usedStems.end()) {
        res.isDuplicate = true;
        res.matchedUrl = stem;
        res.reason = "duplicate_filename_stem";
        return res;
    }

    return res;
}

} // namespace newsbrain::img
