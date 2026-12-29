#ifndef NEWSBRAIN_MULTILINGUAL_CONTEXT_ENGINE_HPP
#define NEWSBRAIN_MULTILINGUAL_CONTEXT_ENGINE_HPP

#include <string>
#include <vector>

namespace newsbrain::img {

class MultilingualContextEngine {
public:
    // Detect ISO 639-1 language code ("ar", "fr", "tr", "es", "en")
    std::string detectLanguage(const std::string& text) const;

    // Produce English cross-language equivalents for known high-frequency news terms
    std::vector<std::string> expandToEnglish(const std::vector<std::string>& keywords,
                                             const std::string& sourceLanguage) const;

    // Normalize text for comparison across languages
    std::string normalize(const std::string& text) const;
};

} // namespace newsbrain::img

#endif // NEWSBRAIN_MULTILINGUAL_CONTEXT_ENGINE_HPP
