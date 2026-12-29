#include "../../include/image_intelligence/image_candidate_collector.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <unordered_set>

namespace newsbrain::img {

std::vector<ImageCandidate> ImageCandidateCollector::filterAndNormalize(
    const std::vector<ImageCandidate>& raw,
    const std::string& pageUrl,
    const std::string& contextText) const {
    std::vector<ImageCandidate> out;
    std::unordered_set<std::string> seen;

    for (const auto& item : raw) {
        std::string resolved = text::resolveUrl(item.url, pageUrl);
        if (resolved.empty() || text::isBlacklistedImageUrl(resolved)) continue;

        std::string canon = text::canonicalizeImageUrl(resolved);
        if (!seen.insert(canon).second) continue;

        // Filter tiny dimensions if known
        if ((item.width > 0 && item.width < 200) || (item.height > 0 && item.height < 150)) {
            continue;
        }

        // Prefilter strong unrelated AI terms when article context is not about AI
        if (text::containsUnrelatedAiTerm(resolved + " " + item.textualMetadata(), contextText)) {
            continue;
        }

        ImageCandidate clean = item;
        clean.url = resolved;
        out.push_back(std::move(clean));
    }
    return out;
}

} // namespace newsbrain::img
