#include "../../include/image_intelligence/geographic_context_analyzer.hpp"
#include "../../include/image_intelligence/image_text_utils.hpp"
#include <unordered_set>

namespace newsbrain::img {

GeographicContext GeographicContextAnalyzer::analyze(const std::string& input) const {
    GeographicContext geo;
    if (input.empty()) return geo;

    std::string norm = text::normalizeMultilingual(input);

    struct GeoEntry {
        const char* needle;
        const char* country;
        const char* region;
        const char* canonicalLocation;
    };

    static const GeoEntry entries[] = {
        {"المغرب", "Morocco", "MENA", "Morocco"},
        {"morocco", "Morocco", "MENA", "Morocco"},
        {"maroc", "Morocco", "MENA", "Morocco"},
        {"الرباط", "Morocco", "MENA", "Rabat"},
        {"rabat", "Morocco", "MENA", "Rabat"},
        {"الدار البيضاء", "Morocco", "MENA", "Casablanca"},
        {"casablanca", "Morocco", "MENA", "Casablanca"},
        {"مراكش", "Morocco", "MENA", "Marrakech"},
        {"طنجه", "Morocco", "MENA", "Tangier"},
        {"مصر", "Egypt", "MENA", "Egypt"},
        {"egypt", "Egypt", "MENA", "Egypt"},
        {"egypte", "Egypt", "MENA", "Egypt"},
        {"القاهره", "Egypt", "MENA", "Cairo"},
        {"cairo", "Egypt", "MENA", "Cairo"},
        {"السعوديه", "Saudi Arabia", "MENA", "Saudi Arabia"},
        {"saudi arabia", "Saudi Arabia", "MENA", "Saudi Arabia"},
        {"الرياض", "Saudi Arabia", "MENA", "Riyadh"},
        {"riyadh", "Saudi Arabia", "MENA", "Riyadh"},
        {"الامارات", "UAE", "MENA", "UAE"},
        {"دبي", "UAE", "MENA", "Dubai"},
        {"dubai", "UAE", "MENA", "Dubai"},
        {"ابوظبي", "UAE", "MENA", "Abu Dhabi"},
        {"قطر", "Qatar", "MENA", "Qatar"},
        {"qatar", "Qatar", "MENA", "Qatar"},
        {"الدوحه", "Qatar", "MENA", "Doha"},
        {"تونس", "Tunisia", "MENA", "Tunisia"},
        {"tunisia", "Tunisia", "MENA", "Tunisia"},
        {"الجزائر", "Algeria", "MENA", "Algeria"},
        {"algeria", "Algeria", "MENA", "Algeria"},
        {"فلسطين", "Palestine", "MENA", "Palestine"},
        {"palestine", "Palestine", "MENA", "Palestine"},
        {"غزه", "Palestine", "MENA", "Gaza"},
        {"gaza", "Palestine", "MENA", "Gaza"},
        {"لبنان", "Lebanon", "MENA", "Lebanon"},
        {"بيروت", "Lebanon", "MENA", "Beirut"},
        {"الاردن", "Jordan", "MENA", "Jordan"},
        {"jordan", "Jordan", "MENA", "Jordan"},
        {"عمان", "Jordan", "MENA", "Amman"},
        {"العراق", "Iraq", "MENA", "Iraq"},
        {"بغداد", "Iraq", "MENA", "Baghdad"},
        {"سوريا", "Syria", "MENA", "Syria"},
        {"دمشق", "Syria", "MENA", "Damascus"},
        {"اليمن", "Yemen", "MENA", "Yemen"},
        {"تركيا", "Turkey", "MENA", "Turkey"},
        {"turkey", "Turkey", "MENA", "Turkey"},
        {"turkiye", "Turkey", "MENA", "Turkey"},
        {"اسطنبول", "Turkey", "MENA", "Istanbul"},
        {"istanbul", "Turkey", "MENA", "Istanbul"},
        {"انقره", "Turkey", "MENA", "Ankara"},
        {"فرنسا", "France", "Europe", "France"},
        {"france", "France", "Europe", "France"},
        {"باريس", "France", "Europe", "Paris"},
        {"paris", "France", "Europe", "Paris"},
        {"اسبانيا", "Spain", "Europe", "Spain"},
        {"spain", "Spain", "Europe", "Spain"},
        {"مدريد", "Spain", "Europe", "Madrid"},
        {"المانيا", "Germany", "Europe", "Germany"},
        {"germany", "Germany", "Europe", "Germany"},
        {"بريطانيا", "UK", "Europe", "UK"},
        {"united kingdom", "UK", "Europe", "UK"},
        {"لندن", "UK", "Europe", "London"},
        {"london", "UK", "Europe", "London"},
        {"امريكا", "United States", "North America", "United States"},
        {"الولايات المتحده", "United States", "North America", "United States"},
        {"united states", "United States", "North America", "United States"},
        {"واشنطن", "United States", "North America", "Washington"},
        {"washington", "United States", "North America", "Washington"},
        {"نيويورك", "United States", "North America", "New York"},
        {"new york", "United States", "North America", "New York"},
        {"روسيا", "Russia", "Europe/Asia", "Russia"},
        {"russia", "Russia", "Europe/Asia", "Russia"},
        {"موسكو", "Russia", "Europe/Asia", "Moscow"},
        {"اوكرانيا", "Ukraine", "Europe", "Ukraine"},
        {"ukraine", "Ukraine", "Europe", "Ukraine"},
        {"الصين", "China", "Asia", "China"},
        {"china", "China", "Asia", "China"},
        {"اليابان", "Japan", "Asia", "Japan"},
        {"japan", "Japan", "Asia", "Japan"},
        {"الهند", "India", "Asia", "India"},
        {"india", "India", "Asia", "India"},
        {"ايران", "Iran", "MENA", "Iran"},
        {"iran", "Iran", "MENA", "Iran"}
    };

    std::unordered_set<std::string> seen;
    for (const auto& entry : entries) {
        if (norm.find(entry.needle) != std::string::npos) {
            if (geo.country.empty()) {
                geo.country = entry.country;
                geo.region = entry.region;
            }
            if (seen.insert(entry.canonicalLocation).second) {
                geo.locations.push_back(entry.canonicalLocation);
            }
        }
    }

    return geo;
}

} // namespace newsbrain::img
