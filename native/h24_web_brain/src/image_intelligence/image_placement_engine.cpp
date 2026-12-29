#include "../../include/image_intelligence/image_placement_engine.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <unordered_map>

namespace newsbrain::img {

std::vector<EnrichedParagraph> ImagePlacementEngine::buildEnrichedParagraphs(
    const std::vector<ParagraphContext>& paragraphs,
    const std::vector<ParagraphImageResult>& imageResults) const {
    std::unordered_map<int, ParagraphImageResult> byIndex;
    for (const auto& ir : imageResults) {
        byIndex[ir.paragraphIndex] = ir;
    }

    std::vector<EnrichedParagraph> out;
    out.reserve(paragraphs.size());
    for (const auto& p : paragraphs) {
        EnrichedParagraph ep;
        ep.paragraphId = p.paragraphId;
        ep.order = p.index;
        ep.text = p.text;

        auto it = byIndex.find(p.index);
        if (it != byIndex.end() &&
            it->second.hasImage &&
            it->second.verificationStatus == VerificationStatus::VERIFIED_APPROVED &&
            !it->second.imageUrl.empty()) {
            ep.hasImage = true;
            ep.imageUrl = it->second.imageUrl;
            ep.imageSource = it->second.imageSource;
            ep.imageRelevanceScore = it->second.relevanceScore;
            ep.verificationStatus = it->second.verificationStatus;
            ep.placement = "after_paragraph";
            ep.caption = it->second.candidate.caption.empty() ? it->second.candidate.title : it->second.candidate.caption;
        } else {
            ep.hasImage = false;
            ep.placement = "none";
        }
        out.push_back(std::move(ep));
    }
    return out;
}

std::string ImagePlacementEngine::buildEnrichedHtml(const std::vector<EnrichedParagraph>& paragraphs) const {
    std::string html;
    for (const auto& ep : paragraphs) {
        html += "<p data-nb-paragraph-id=\"" + text::escapeHtmlAttr(ep.paragraphId) + "\">" +
                text::escapeHtmlAttr(ep.text) + "</p>\n";
        if (ep.hasImage && ep.verificationStatus == VerificationStatus::VERIFIED_APPROVED) {
            html += "<figure data-nb-verified=\"true\" data-nb-paragraph-id=\"" +
                    text::escapeHtmlAttr(ep.paragraphId) + "\" data-nb-source=\"" +
                    text::escapeHtmlAttr(ep.imageSource) + "\" data-nb-score=\"" +
                    std::to_string(static_cast<int>(ep.imageRelevanceScore)) + "\">";
            html += "<img src=\"" + text::escapeHtmlAttr(ep.imageUrl) + "\" alt=\"" +
                    text::escapeHtmlAttr(ep.caption) + "\" loading=\"lazy\" />";
            if (!ep.caption.empty()) {
                html += "<figcaption>" + text::escapeHtmlAttr(ep.caption) + "</figcaption>";
            }
            html += "</figure>\n";
        }
    }
    return html;
}

std::string ImagePlacementEngine::buildPlainContent(const std::vector<EnrichedParagraph>& paragraphs) const {
    std::string out;
    for (size_t i = 0; i < paragraphs.size(); ++i) {
        if (i > 0) out += "\n\n";
        out += paragraphs[i].text;
    }
    return out;
}

} // namespace newsbrain::img
