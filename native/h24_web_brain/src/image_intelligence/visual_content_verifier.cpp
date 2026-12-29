#include "../../include/image_intelligence/visual_content_verifier.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <algorithm>

namespace newsbrain::img {

void VisualContentVerifier::setVisionBackend(std::shared_ptr<IVisionModelBackend> backend) {
    visionBackend_ = std::move(backend);
}

VisualVerificationResult VisualContentVerifier::verifyDeterministic(
    const ParagraphContext& context,
    const ImageCandidate& candidate) const {
    VisualVerificationResult res;
    res.candidate = candidate;
    res.method = "deterministic_cpp_verifier";

    std::string ctxText = context.contextualText();
    std::string meta = candidate.url + " " + candidate.textualMetadata();
    std::string lowerMeta = text::toLowerAscii(meta);

    // 1. Strong unrelated-content rejection (e.g. AI artwork on non-AI news)
    if (text::containsUnrelatedAiTerm(meta, ctxText)) {
        res.isLikelyUnrelated = true;
        res.compatibility = 0.0;
        res.explanation = "Candidate contains unrelated AI/generative terms absent from article context";
        return res;
    }

    // 2. Generic stock / graphic / icon detection
    static const char* stockSignals[] = {
        "shutterstock", "gettyimages", "istockphoto", "dreamstime",
        "123rf", "depositphotos", "vecteezy", "clipart", "vector-art",
        "stock-illustration", "watermark", "infographic-template"
    };
    for (const auto* sig : stockSignals) {
        if (lowerMeta.find(sig) != std::string::npos) {
            res.isGenericStock = true;
            res.compatibility = 0.25;
            res.explanation = std::string("Generic/watermarked stock indicator: ") + sig;
            return res;
        }
    }

    // 3. Resolution / aspect ratio quality check when dimensions are available
    if (candidate.width > 0 && candidate.height > 0) {
        if (candidate.width < 250 || candidate.height < 180) {
            res.isLowQuality = true;
            res.compatibility = 0.2;
            res.explanation = "Image dimensions too small for news article display";
            return res;
        }
        double ratio = static_cast<double>(candidate.width) / static_cast<double>(candidate.height);
        if (ratio > 3.5 || ratio < 0.35) {
            res.isLowQuality = true;
            res.compatibility = 0.2;
            res.explanation = "Extreme aspect ratio unsuitable for editorial placement";
            return res;
        }
    }

    // 4. Contextual compatibility estimate from metadata overlap + trusted publisher bonus
    double score = candidate.isEmbedded ? 0.65 : 0.45;
    auto ctxTokens = text::tokenize(ctxText);
    auto metaTokens = text::tokenize(candidate.textualMetadata());
    int hits = 0;
    for (const auto& mt : metaTokens) {
        if (std::find(ctxTokens.begin(), ctxTokens.end(), mt) != ctxTokens.end()) {
            ++hits;
        }
    }
    score += std::min(0.35, hits * 0.10);
    if (candidate.provider == "wikimedia" || candidate.provider == "wikipedia") {
        score += 0.08;
    }

    res.compatibility = std::clamp(score, 0.0, 1.0);
    res.explanation = "verified_metadata_and_quality (hits=" + std::to_string(hits) + ")";
    return res;
}

std::vector<VisualVerificationResult> VisualContentVerifier::verify(
    const ParagraphContext& context,
    const std::vector<ImageCandidate>& candidates) const {
    std::vector<VisualVerificationResult> out;
    out.reserve(candidates.size());

    for (const auto& c : candidates) {
        if (visionBackend_ && visionBackend_->isAvailable()) {
            VisualVerificationResult r = visionBackend_->verifyCandidate(context, c);
            if (!r.method.empty()) {
                out.push_back(std::move(r));
                continue;
            }
        }
        out.push_back(verifyDeterministic(context, c));
    }
    return out;
}

} // namespace newsbrain::img
