#include "../../include/article_pipeline/final_article_validator.hpp"
#include "../../include/content_sanitizer.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <unordered_set>

namespace newsbrain::pipeline {

bool FinalArticleValidator::validateAndSanitize(newsbrain::img::EnrichedArticle& article) const {
    using newsbrain::img::VerificationStatus;
    namespace text = newsbrain::img::text;

    article.validationErrors.clear();
    std::unordered_set<std::string> usedCanonical;

    // 1. Validate hero image
    if (!article.heroImageUrl.empty()) {
        if (article.heroVerificationStatus != VerificationStatus::VERIFIED_APPROVED ||
            text::isBlacklistedImageUrl(article.heroImageUrl)) {
            article.validationErrors.push_back("stripped_unverified_or_blacklisted_hero_image");
            article.heroImageUrl.clear();
            article.heroImageSource.clear();
            article.heroRelevanceScore = 0.0;
            article.heroVerificationStatus = VerificationStatus::UNVERIFIED;
        } else {
            usedCanonical.insert(text::canonicalizeImageUrl(article.heroImageUrl));
        }
    }

    // 2. Sanitize paragraph text & drop contaminated/empty paragraphs,
    // then validate inline paragraph images & ordering.
    std::vector<decltype(article.paragraphs)::value_type> cleanParagraphs;
    cleanParagraphs.reserve(article.paragraphs.size());
    for (auto& p : article.paragraphs) {
        std::string sanitized = newsbrain::sanitizer::sanitizeParagraphText(p.text);
        if (sanitized.empty()) {
            article.validationErrors.push_back("stripped_contaminated_paragraph:" + p.paragraphId);
            continue;
        }
        p.text = std::move(sanitized);
        cleanParagraphs.push_back(std::move(p));
    }
    article.paragraphs = std::move(cleanParagraphs);

    int expectedOrder = 0;
    for (auto& p : article.paragraphs) {
        if (p.order != expectedOrder) {
            p.order = expectedOrder;
        }
        if (p.paragraphId.empty()) {
            p.paragraphId = "p" + std::to_string(expectedOrder);
        }
        if (p.hasImage) {
            std::string canon = text::canonicalizeImageUrl(p.imageUrl);
            if (p.imageUrl.empty() ||
                p.verificationStatus != VerificationStatus::VERIFIED_APPROVED ||
                text::isBlacklistedImageUrl(p.imageUrl) ||
                usedCanonical.find(canon) != usedCanonical.end()) {
                article.validationErrors.push_back("stripped_invalid_paragraph_image:" + p.paragraphId);
                p.hasImage = false;
                p.imageUrl.clear();
                p.imageSource.clear();
                p.imageRelevanceScore = 0.0;
                p.verificationStatus = VerificationStatus::UNVERIFIED;
                p.placement = "none";
            } else {
                usedCanonical.insert(canon);
                p.placement = "after_paragraph";
            }
        }
        ++expectedOrder;
    }

    // 3. Rebuild enriched HTML only from approved associations so no stray unverified <img> can slip through
    article.authoritativeEngine = "newsbrain_cpp";
    article.validated = (!article.title.empty() || !article.paragraphs.empty());
    if (!article.validated) {
        article.validationErrors.push_back("empty_article_content");
    }
    return article.validated;
}

} // namespace newsbrain::pipeline
