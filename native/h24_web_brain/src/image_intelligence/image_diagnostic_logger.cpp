#include "../../include/image_intelligence/image_diagnostic_logger.hpp"
#include "../../include/image_intelligence/image_config.hpp"

namespace newsbrain::img {

void ImageDiagnosticLogger::record(const ParagraphDiagnostic& entry) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (entries_.size() >= DiagnosticConfig{}.maxDiagnosticEntries) {
        entries_.pop_front();
    }
    entries_.push_back(entry);
}

std::vector<ParagraphDiagnostic> ImageDiagnosticLogger::forArticle(const std::string& articleIdOrUrl) const {
    std::lock_guard<std::mutex> lock(mutex_);
    std::vector<ParagraphDiagnostic> out;
    for (const auto& e : entries_) {
        if (e.articleId == articleIdOrUrl) out.push_back(e);
    }
    return out;
}

nlohmann::json ImageDiagnosticLogger::forArticleJson(const std::string& articleIdOrUrl) const {
    auto list = forArticle(articleIdOrUrl);
    nlohmann::json arr = nlohmann::json::array();
    for (const auto& e : list) arr.push_back(e.toJson());
    return arr;
}

void ImageDiagnosticLogger::clear() {
    std::lock_guard<std::mutex> lock(mutex_);
    entries_.clear();
}

} // namespace newsbrain::img
