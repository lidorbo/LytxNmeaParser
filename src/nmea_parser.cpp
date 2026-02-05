#include "nmea_parser.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <iostream>

NmeaParser::NmeaParser(const std::string&  filePath) 
{
  ReadNmeaTextFileToVector(filePath);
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

        // Filter for $GPRMC sentences only, as they contain the essential recommended 
        // minimum navigation data (Lat/Lon, Speed, and Status)
        if (line.find("$GPRMC") == std::string::npos) continue;

        if (ValidateChecksum(line) == false){
            std::cout << "Invalid Checksum at: " << line << std::endl;
            continue;
        }

         m_linesVec.push_back(line);
    }

    std::cout << "Successfully loaded " << m_linesVec.size() << " lines." << std::endl;
    file.close();
}

bool NmeaParser::ValidateChecksum(const std::string& line) {
    // 1. Validation: A valid NMEA line must have '$' and '*'
    size_t starPos = line.find('*');
    if (line[0] != '$' || starPos == std::string::npos) {
        return false;
    }

    // 2. Extract the checksum from the line (the two chars after '*')
    if (starPos + 2 >= line.length()) return false;
    std::string hexChecksum = line.substr(starPos + 1, 2);
    
    // Convert hex string to integer
    int expectedChecksum = std::stoi(hexChecksum, nullptr, 16);

    // 3. Calculate XOR of all characters between '$' and '*'
    int calculatedChecksum = 0;
    for (size_t i = 1; i < starPos; ++i) {
        calculatedChecksum ^= line[i];
    }

    // 4. Compare
    return calculatedChecksum == expectedChecksum;
}