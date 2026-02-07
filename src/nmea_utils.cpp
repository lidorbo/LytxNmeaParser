#include "nmea_utils.h"
#include <sstream>

std::vector<std::string> NmeaUtils::SplitString(const std::string& s, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(s);
    while (std::getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
  
    if (!s.empty() && s.back() == delimiter) {
        tokens.push_back("");
    }
    
    return tokens;
}

/**
 * Converts NMEA GPS coordinates from DDMM.MMMM format to Decimal Degrees.
 * * Logic:
 * 1. NMEA stores coordinates as Degrees + Minutes (e.g., 3211.100 is 32° 11.1').
 * 2. Minutes are extracted and divided by 60 to get the decimal fraction.
 * 3. Decimal Degrees = Degrees + (Minutes / 60).
 * 4. Sign is inverted for South (S) or West (W) hemispheres.
 * * @param rawValue The coordinate string from the NMEA sentence (e.g., "3211.100").
 * @param direction The orientation character ('N', 'S', 'E', or 'W').
 * @return The coordinate in Decimal Degrees format (e.g., 32.185).
 */
double NmeaUtils::ConvertToDecimalDegrees(const std::string& rawValue, const std::string& direction) {
    if (rawValue.empty()) return 0.0;
    
    try {
        size_t dotPos = rawValue.find('.');
        if (dotPos == std::string::npos) return 0.0;

        int degreesCount = (dotPos < 5) ? 2 : 3;
        double degrees = std::stod(rawValue.substr(0, degreesCount));
        double minutes = std::stod(rawValue.substr(degreesCount));

        double decimal = degrees + (minutes / 60.0);
        if (direction == "S" || direction == "W") decimal *= -1.0;
        
        return decimal;
    } catch (...) {
        return 0.0;
    }
}