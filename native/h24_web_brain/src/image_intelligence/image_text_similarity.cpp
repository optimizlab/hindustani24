#include "../../include/image_intelligence/image_text_similarity.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>

namespace newsbrain::img {

void ImageTextSimilarity::setDenseBackend(std::shared_ptr<IDenseEmbeddingBackend> backend) {
    denseBackend_ = std::move(backend);
}

double ImageTextSimilarity::computeLexicalSimilarity(const std::string& contextText,
                                                     const ImageCandidate& candidate,
                                                     std::string& detailsOut) const {
    auto ctxTokens = text::tokenize(contextText);
    auto candTokens = text::tokenize(candidate.textualMetadata() + " " + candidate.url);

    if (ctxTokens.empty() || candTokens.empty()) {
        detailsOut = "empty_tokens";
        return 0.0;
    }

    std::unordered_map<std::string, double> v1, v2;
    for (const auto& t : ctxTokens) v1[t] += 1.0;
    for (const auto& t : candTokens) v2[t] += 1.0;

    double dot = 0.0;
    int matched = 0;
    for (const auto& [term, w1] : v1) {
        auto it = v2.find(term);
        if (it != v2.end()) {
            dot += w1 * it->second;
            ++matched;
        }
    }

    double n1 = 0.0, n2 = 0.0;
    for (const auto& [_, w] : v1) n1 += w * w;
    for (const auto& [_, w] : v2) n2 += w * w;

    double cosine = (n1 > 0.0 && n2 > 0.0) ? (dot / (std::sqrt(n1) * std::sqrt(n2))) : 0.0;
    // Boost slightly for multiple distinct token hits
    double overlapBonus = std::min(0.25, matched * 0.05);
    double score = std::clamp(cosine * 0.85 + overlapBonus, 0.0, 1.0);
    detailsOut = "matched_terms=" + std::to_string(matched);
    return score;
}

std::vector<SimilarityResult> ImageTextSimilarity::compare(
    const ParagraphContext& context,
    const std::vector<ImageCandidate>& candidates) const {
    std::vector<SimilarityResult> results;
    results.reserve(candidates.size());

    std::string ctxText = context.contextualText();
    for (const auto& c : candidates) {
        SimilarityResult r;
        r.candidate = c;

        if (denseBackend_ && denseBackend_->isAvailable()) {
            double denseScore = denseBackend_->computeSimilarity(ctxText, c);
            if (denseScore >= 0.0) {
                r.similarity = std::clamp(denseScore, 0.0, 1.0);
                r.dense = true;
                r.method = denseBackend_->backendName();
                r.details = "dense_embedding";
                results.push_back(std::move(r));
                continue;
            }
        }

        r.similarity = computeLexicalSimilarity(ctxText, c, r.details);
        r.dense = false;
        r.method = "tfidf_multilingual";
        results.push_back(std::move(r));
    }

    std::sort(results.begin(), results.end(), [](const auto& a, const auto& b) {
        return a.similarity > b.similarity;
    });
    return results;
}

} // namespace newsbrain::img
