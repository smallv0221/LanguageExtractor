/**
 * LanguageExtractor Plugin
 * 
 * Extracts language information from HTML documents by analyzing the lang attribute.
 */

#include <string>
#include <regex>
#include <algorithm>
#include <cstring>
#include <vector>

// Static buffer for returning the result
static char resultBuffer[64];

extern "C" {

const char* ExtractLanguage(const char* htmlContent) {
    if (htmlContent == nullptr || strlen(htmlContent) == 0) {
        strcpy(resultBuffer, "unknown");
        return resultBuffer;
    }
    
    std::string html(htmlContent);
    
    // Patterns to match lang attribute in html tag
    std::vector<std::regex> patterns = {
        std::regex(R"(<html[^>]*\slang=[\"']([^\"']+)[\"'])", std::regex::icase),
        std::regex(R"(<html[^>]*\sxml:lang=[\"']([^\"']+)[\"'])", std::regex::icase)
    };
    
    for (const auto& pattern : patterns) {
        std::smatch match;
        if (std::regex_search(html, match, pattern) && match.size() > 1) {
            std::string lang = match[1].str();
            
            // Convert to lowercase
            std::transform(lang.begin(), lang.end(), lang.begin(), ::tolower);
            
            // Extract primary language code (e.g., "en-US" -> "en")
            size_t dashPos = lang.find('-');
            if (dashPos != std::string::npos) {
                lang = lang.substr(0, dashPos);
            }
            
            // Copy to result buffer (safely)
            strncpy(resultBuffer, lang.c_str(), sizeof(resultBuffer) - 1);
            resultBuffer[sizeof(resultBuffer) - 1] = '\0';
            return resultBuffer;
        }
    }
    
    strcpy(resultBuffer, "unknown");
    return resultBuffer;
}

} // extern "C"
