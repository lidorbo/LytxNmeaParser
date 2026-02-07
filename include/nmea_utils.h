#ifndef NMEA_UTILS_H
#define NMEA_UTILS_H

#include <vector>
#include <string>

class NmeaUtils {
public:
    // Static methods can be called using NmeaUtils::MethodName()
    static std::vector<std::string> SplitString(const std::string& s, char delimiter);
    static double ConvertToDecimalDegrees(const std::string& rawValue, const std::string& direction);
};

#endif