#include "nmea_utils.h"
#include <sstream>
#include <iomanip>
#include <fstream>
#include <iostream>
#include <cmath>

bool NmeaUtils::debugMode = false;

void NmeaUtils::Log(const std::string& msg) {
        if (debugMode) std::cout << "[DEBUG] " << msg << std::endl;
 }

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

void NmeaUtils::GenerateJsonFile(const std::vector<gps_fix_t>& route, const std::string& filename) 
{
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Error: Could not create file " << filename << std::endl;
        return;
    }
    
    file << "{\n";
    file << "  \"route\": [\n";
    
    for (size_t i = 0; i < route.size(); i++) {
        file << "    {\n";
        file << "      \"latitude\": " << std::fixed << std::setprecision(6) 
             << route[i].latitude << ",\n";
        file << "      \"longitude\": " << std::fixed << std::setprecision(6) 
             << route[i].longitude << ",\n";
        file << "      \"speed\": " << std::fixed << std::setprecision(1) 
             << route[i].speed << "\n";
        file << "    }";
        
        if (i < route.size() - 1) {
            file << ",";
        }
        file << "\n";
    }
    
    file << "  ]\n";
    file << "}\n";
    
    file.close();
    
    std::cout << "JSON output saved to: " << filename << std::endl;
}

  std::vector<std::string> NmeaUtils::GenerateMapsURL(const std::vector<gps_fix_t>& route) {
    std::vector<std::string> urls;
    const std::string baseUrl = "https://www.google.com/maps/dir/";
    
    // Iterate through the entire route in steps of MAX_GOOGLE_WAYPOINTS
    for (size_t i = 0; i < route.size(); i += MAX_GOOGLE_WAYPOINTS) {
        std::string currentUrl = baseUrl;
        
        // Determine the end of the current chunk
        size_t chunkEnd = std::min(i + MAX_GOOGLE_WAYPOINTS, route.size());

        for (size_t j = i; j < chunkEnd; ++j) {
            currentUrl += std::to_string(route[j].latitude) + "," + 
                          std::to_string(route[j].longitude);
            
            // Add separator if it's not the last point in the CURRENT chunk
            if (j < chunkEnd - 1) {
                currentUrl += "/";
            }
        }
        
        urls.push_back(currentUrl);
    }
    
    return urls;
}