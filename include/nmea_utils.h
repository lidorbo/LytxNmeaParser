#ifndef NMEA_UTILS_H
#define NMEA_UTILS_H

#include <vector>
#include <string>
#include "gpsd.h"
#define MAX_GOOGLE_WAYPOINTS 10

class NmeaUtils {
public:
    // Static methods can be called using NmeaUtils::MethodName()
    static std::vector<std::string> SplitString(const std::string& s, char delimiter);
    static double ConvertToDecimalDegrees(const std::string& rawValue, const std::string& direction);
    static void GenerateJsonFile(const std::vector<gps_fix_t>& route, const std::string& filename);
    static std::vector<std::string> GenerateMapsURL(const std::vector<gps_fix_t>& route);
    static void Log(const std::string& msg);
    static bool debugMode;
    
};

#endif