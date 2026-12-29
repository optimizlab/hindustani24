#ifndef NEWSBRAIN_IMAGE_DIAGNOSTIC_LOGGER_HPP
#define NEWSBRAIN_IMAGE_DIAGNOSTIC_LOGGER_HPP

#include "image_types.hpp"
#include <deque>
#include <mutex>
#include <string>
#include <vector>

namespace newsbrain::img {

class ImageDiagnosticLogger {
public:
    void record(const ParagraphDiagnostic& entry);
    std::vector<ParagraphDiagnostic> forArticle(const std::string& articleIdOrUrl) const;
    nlohmann::json forArticleJson(const std::string& articleIdOrUrl) const;
    void clear();

private:
    mutable std::mutex mutex_;
    std::deque<ParagraphDiagnostic> entries_;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_IMAGE_DIAGNOSTIC_LOGGER_HPP
