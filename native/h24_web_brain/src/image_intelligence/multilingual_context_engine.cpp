#include "../../include/image_intelligence/multilingual_context_engine.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <unordered_map>
#include <unordered_set>

namespace newsbrain::img {

std::string MultilingualContextEngine::detectLanguage(const std::string& input) const {
    if (input.empty()) return "en";
    size_t pos = 0;
    int arabicCount = 0;
    int latinCount = 0;
    int frenchHints = 0;
    int turkishHints = 0;
    int spanishHints = 0;

    while (pos < input.size()) {
        uint32_t cp = text::nextUtf8(input, pos);
        if ((cp >= 0x0600 && cp <= 0x06FF) || (cp >= 0x0750 && cp <= 0x077F) || (cp >= 0x08A0 && cp <= 0x08FF)) {
            ++arabicCount;
        } else if ((cp >= 'A' && cp <= 'Z') || (cp >= 'a' && cp <= 'z')) {
            ++latinCount;
        } else if (cp == 0x00E9 || cp == 0x00E8 || cp == 0x00EA || cp == 0x00E0 || cp == 0x00E7 || cp == 0x00F4 || cp == 0x00FB) {
            ++frenchHints;
        } else if (cp == 0x011F || cp == 0x011E || cp == 0x0131 || cp == 0x0130 || cp == 0x015F || cp == 0x015E) {
            ++turkishHints;
        } else if (cp == 0x00F1 || cp == 0x00D1 || cp == 0x00BF || cp == 0x00A1 || cp == 0x00ED || cp == 0x00FA) {
            ++spanishHints;
        }
    }

    if (arabicCount > 10 && arabicCount >= latinCount / 2) return "ar";
    if (turkishHints >= 2) return "tr";

    std::string lower = text::toLowerAscii(input);
    auto countMarker = [&](const char* marker) {
        size_t found = 0;
        int c = 0;
        while ((found = lower.find(marker, found)) != std::string::npos) {
            ++c;
            found += 2;
            if (c >= 4) break;
        }
        return c;
    };

    frenchHints += countMarker(" les ") + countMarker(" des ") + countMarker(" dans ") + countMarker(" pour ");
    spanishHints += countMarker(" los ") + countMarker(" las ") + countMarker(" del ") + countMarker(" para ");
    turkishHints += countMarker(" bir ") + countMarker(" ile ") + countMarker(" icin ");

    if (frenchHints >= 3 && frenchHints >= spanishHints && frenchHints >= turkishHints) return "fr";
    if (spanishHints >= 3 && spanishHints >= frenchHints && spanishHints >= turkishHints) return "es";
    if (turkishHints >= 3) return "tr";
    return "en";
}

std::vector<std::string> MultilingualContextEngine::expandToEnglish(
    const std::vector<std::string>& keywords,
    const std::string& sourceLanguage) const {
    if (sourceLanguage == "en") return {};

    static const std::unordered_map<std::string, std::string> glossary = {
        // Arabic (normalized) -> English
        {"المغرب", "Morocco"}, {"الرباط", "Rabat"}, {"الدار", "Casablanca"},
        {"مصر", "Egypt"}, {"القاهره", "Cairo"}, {"السعوديه", "Saudi Arabia"},
        {"الرياض", "Riyadh"}, {"الامارات", "UAE"}, {"دبي", "Dubai"},
        {"قطر", "Qatar"}, {"الدوحه", "Doha"}, {"الاردن", "Jordan"},
        {"تونس", "Tunisia"}, {"الجزائر", "Algeria"}, {"فلسطين", "Palestine"},
        {"غزه", "Gaza"}, {"لبنان", "Lebanon"}, {"بيروت", "Beirut"},
        {"سوريا", "Syria"}, {"العراق", "Iraq"}, {"بغداد", "Baghdad"},
        {"اليمن", "Yemen"}, {"تركيا", "Turkey"}, {"اسطنبول", "Istanbul"},
        {"فرنسا", "France"}, {"باريس", "Paris"}, {"اسبانيا", "Spain"},
        {"امريكا", "United States"}, {"روسيا", "Russia"}, {"اوكرانيا", "Ukraine"},
        {"الصين", "China"}, {"ايران", "Iran"}, {"اقتصاد", "economy"},
        {"اسعار", "prices"}, {"النفط", "oil"}, {"طاقه", "energy"},
        {"حكومه", "government"}, {"برلمان", "parliament"}, {"انتخابات", "election"},
        {"كره", "football"}, {"مباراه", "match"}, {"ملعب", "stadium"},
        {"منتخب", "national team"}, {"دوري", "league"}, {"بطوله", "championship"},
        {"صحه", "health"}, {"مستشفي", "hospital"}, {"زلزال", "earthquake"},
        {"فيضان", "flood"}, {"طوارئ", "emergency"}, {"مطار", "airport"},
        {"تعليم", "education"}, {"جامعه", "university"}, {"تقنيه", "technology"},
        {"ذكاء", "artificial intelligence"}, {"سوق", "market"}, {"بنك", "bank"},
        // French -> English
        {"maroc", "Morocco"}, {"egypte", "Egypt"}, {"economie", "economy"},
        {"gouvernement", "government"}, {"election", "election"}, {"elections", "election"},
        {"seisme", "earthquake"}, {"inondation", "flood"}, {"sante", "health"},
        {"hopital", "hospital"}, {"football", "football"}, {"marche", "market"},
        {"energie", "energy"}, {"petrole", "oil"}, {"climat", "climate"},
        // Spanish -> English
        {"marruecos", "Morocco"}, {"egipto", "Egypt"}, {"economia", "economy"},
        {"gobierno", "government"}, {"terremoto", "earthquake"}, {"salud", "health"},
        {"futbol", "football"}, {"energia", "energy"}, {"petroleo", "oil"},
        // Turkish -> English
        {"turkiye", "Turkey"}, {"ekonomi", "economy"}, {"hukumet", "government"},
        {"deprem", "earthquake"}, {"saglik", "health"}, {"futbol", "football"},
        {"enerji", "energy"}, {"petrol", "oil"}
    };

    std::vector<std::string> out;
    std::unordered_set<std::string> seen;
    for (const auto& kw : keywords) {
        std::string norm = text::normalizeMultilingual(kw);
        auto it = glossary.find(norm);
        if (it != glossary.end() && seen.insert(it->second).second) {
            out.push_back(it->second);
        }
    }
    return out;
}

std::string MultilingualContextEngine::normalize(const std::string& input) const {
    return text::normalizeMultilingual(input);
}

} // namespace newsbrain::img
