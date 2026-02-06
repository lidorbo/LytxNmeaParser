#include "nmea_parser.h"
#include <fstream>
#include <sstream>
#include <cmath>
#include <iostream>

NmeaParser::NmeaParser(const std::string&  filePath) 
{
  InitHandlerFuncMap();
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
        //if (line.back() == '\r') line.pop_back();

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

bool NmeaParser::HandleRMCSentence(const std::string& sentence)
{
   std::cout << sentence << std::endl;

   return false;
}

bool NmeaParser::HandleGGASentence(const std::string& sentence)
{
   std::cout << sentence << std::endl;
   return false;
}

