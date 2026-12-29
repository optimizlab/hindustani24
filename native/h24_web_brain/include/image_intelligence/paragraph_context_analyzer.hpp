#ifndef NEWSBRAIN_PARAGRAPH_CONTEXT_ANALYZER_HPP
#define NEWSBRAIN_PARAGRAPH_CONTEXT_ANALYZER_HPP

#include "image_types.hpp"
#include "geographic_context_analyzer.hpp"
#include <vector>

namespace newsbrain::img {

class ParagraphContextAnalyzer {
public:
    // Segment article content/HTML into ordered paragraphs with stable IDs and context.
    std::vector<ParagraphContext> segmentAndAnalyze(const ArticleContext& article) const;

private:
    GeographicContextAnalyzer geoAnalyzer_;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_PARAGRAPH_CONTEXT_ANALYZER_HPP
