#include "nmea_parser.h"
#include "nmea_utils.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <iostream>
#include <cstring>  

NmeaParser::NmeaParser(const std::string&  filePath) 
{
  InitHandlerFuncMap();
  ReadNmeaTextFileToVector(filePath);
  ProcessAllLines();
}

void NmeaParser::ReadNmeaTextFileToVector(const std::string&  filePath)
{
    std::ifstream file(filePath);

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file " << filePath << std::endl;
    }

    std::string line;
    while (std::getline(file, line)) 
    {
        if (line.empty()) continue;

        // Remove trailing carriage return (\r) to ensure cross-platform compatibility.
        // This prevents checksum validation failures when processing Windows-style CRLF files on Linux.
        if (line.back() == '\r') line.pop_back();

        if (ValidateChecksum(line) == false){
            std::cout << "Invalid Checksum at: " << line << std::endl;
            continue;
        }

         m_linesVec.push_back(line);
    }

    std::cout << "Successfully loaded " << m_linesVec.size() << " lines." << std::endl;
    file.close();
}

bool NmeaParser::ValidateChecksum(const std::string& line) 
{
    // 1. Validation: A valid NMEA line must have '$' and '*'
    // 2. Extract the checksum from the line (the two chars after '*')
    if (line.empty() || line[0] != '$')
        return false;

    const size_t starPos = line.find('*');
    if (starPos == std::string::npos || starPos + 2 >= line.size())
        return false;

    int expectedChecksum = 0;
    try {
        expectedChecksum = std::stoi(line.substr(starPos + 1, 2), nullptr, 16);
    } catch (...) {
        return false;
    }
    // 3. Calculate XOR of all characters between '$' and '*'
    uint8_t calculatedChecksum = 0;
    for (size_t i = 1; i < starPos; ++i) {
        calculatedChecksum ^= static_cast<uint8_t>(line[i]);
    }

    return calculatedChecksum == expectedChecksum;  
}

void NmeaParser::InitHandlerFuncMap()
{
    m_handlers[SENTENCE_GPRMC] = [this](const std::string& sentence) {
        return this->HandleRMCSentence(sentence);
    };

    m_handlers[SENTENCE_GPGGA] = [this](const std::string& sentence) {
        return this->HandleGGASentence(sentence);
    };
}

/**
 * Handles RMC (Recommended Minimum Navigation Information)
 * Extracts: Latitude, Longitude, and Speed.
 */
bool NmeaParser::HandleRMCSentence(const std::string& sentence) {
    // 1. Split using our static utility
    std::vector<std::string> tokens = NmeaUtils::SplitString(sentence, ',');

    // 2. Basic validation: RMC needs at least 10 tokens 
    // and status 'A' (Active) for the data to be valid.
    if (tokens.size() < 10 || tokens[2] != "A") {
        return false;
    }

    try {
        // 3. Extract and convert Coordinates using NmeaUtils
        double lat = NmeaUtils::ConvertToDecimalDegrees(tokens[3], tokens[4]);
        double lon = NmeaUtils::ConvertToDecimalDegrees(tokens[5], tokens[6]);

        // Check for duplicate coordinates
        if (IsDuplicate(lat, lon)) {
            std::cout << "[RMC] Duplicate coordinates detected. Skipping..." << std::endl;
            return false; 
        }

        // 4. Extract Speed (Field 7 is in Knots, convert to km/h)
        double speedKnots = std::stod(tokens[7]);
       // double speedKmh = speedKnots * 1.852; Optoinal ?

       /* std::cout << "[RMC] Lat: " << lat << ", Lon: " << lon 
                  << ", Speed: " << speedKmh << " km/h" << std::endl;*/

        AddValidNmeaToVec(lat, lon, speedKnots);
        return true;
    } catch (const std::exception& e) {
        // Safe guard against malformed numeric strings
        return false;
    }
}

/**
 * Handles GGA (Global Positioning System Fix Data)
 * Extracts: Latitude, Longitude, and Altitude.
 */
bool NmeaParser::HandleGGASentence(const std::string& sentence) {
    std::vector<std::string> tokens = NmeaUtils::SplitString(sentence, ',');

    // 1. Basic validation: GGA needs at least 10 tokens 
    // and Fix Quality (Field 6) != '0' (0 means no fix).
    if (tokens.size() < 10 || tokens[6] == "0") {
        return false;
    }

    try {
        // 2. Extract and convert Coordinates (In GGA, Lat/Lon start at index 2)
        double lat = NmeaUtils::ConvertToDecimalDegrees(tokens[2], tokens[3]);
        double lon = NmeaUtils::ConvertToDecimalDegrees(tokens[4], tokens[5]);

        // Check for duplicate coordinates
        if (IsDuplicate(lat, lon)) {
            std::cout << "[GGA] Duplicate coordinates detected. Skipping..." << std::endl;
            return false; 
        }

       /*std::cout << "[GGA] Lat: " << lat << ", Lon: " << lon 
                  << ", Altitude: " << altitude << " m" << std::endl;*/ 

        AddValidNmeaToVec(lat, lon);
        return true;
    } catch (const std::exception& e) {
        return false;
    }
}

bool NmeaParser::IsDuplicate(double lat, double lon) {
    if (m_hasLastPoint && m_lastLat == lat && m_lastLon == lon) {
        return true;
    }
    // Update last known point
    m_lastLat = lat;
    m_lastLon = lon;
    m_hasLastPoint = true;
    return false;
}

/**
 * Iterates through all loaded lines, identifies the sentence type,
 * and dispatches it to the appropriate handler.
 */
void NmeaParser::ProcessAllLines() {
    if (m_linesVec.empty()) {
        std::cout << "No data to process. Please load a file first." << std::endl;
        return;
    }

    std::cout << "Starting NMEA processing..." << std::endl;
    std::cout << "--------------------------------" << std::endl;

    for (const std::string& line : m_linesVec) {
        if (line.empty()) continue;

        // 1. Split the line to get the first token (e.g., "$GPRMC")
        std::vector<std::string> tokens = NmeaUtils::SplitString(line, ',');
        if (tokens.empty()) continue;

        // 2. Extract the sentence type (5 chars, starting from index 1)
        // Example: "$GPRMC" -> "RMC", "$GPGGA" -> "GGA"
        std::string firstToken = tokens[0];
        if (firstToken.length() < 6) continue; // Basic validation for "$GPXXX"
        
        std::string type = firstToken.substr(1, 5);

        // 3. Dispatch to the correct handler using the Map
        auto it = m_handlers.find(type);
        if (it != m_handlers.end()) {
            // it->second is the Lambda/Function stored in the map
            // We pass the raw 'line' because your Handlers expect const std::string&
            it->second(line); 
        } else {
            // Optional: Log unknown types for debugging
            // std::cout << "Skipping unknown sentence type: " << type << std::endl;
        }
    }
    
    for(auto n : m_validNmeaVec)
    {
        std::cout << "m_validNmeaVec = " << n.latitude << " " << n.longitude << " " << n.speed << std::endl;
    }

    std::cout << "--------------------------------" << std::endl;
    std::cout << "Processing completed." << std::endl;
}

void NmeaParser::AddValidNmeaToVec(const double lat, const double lon, const double speed)
{
   gps_fix_t nmeaData;
   std::memset(&nmeaData, 0, sizeof(nmeaData));

   nmeaData.latitude = lat;
   nmeaData.longitude = lon;
   nmeaData.speed = speed;

   m_validNmeaVec.push_back(nmeaData);
}