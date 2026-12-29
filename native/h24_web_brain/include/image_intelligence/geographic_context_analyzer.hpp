#ifndef NEWSBRAIN_GEOGRAPHIC_CONTEXT_ANALYZER_HPP
#define NEWSBRAIN_GEOGRAPHIC_CONTEXT_ANALYZER_HPP

#include <string>
#include <vector>

namespace newsbrain::img {

struct GeographicContext {
    std::string country;
    std::string region;
    std::vector<std::string> locations;
};

class GeographicContextAnalyzer {
public:
    GeographicContext analyze(const std::string& text) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_GEOGRAPHIC_CONTEXT_ANALYZER_HPP
