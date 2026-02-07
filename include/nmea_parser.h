#ifndef ROUTE_PARSER_H
#define ROUTE_PARSER_H

#include <string>
#include <vector>
#include <map>
#include <functional>
#include "gpsd.h"

class NmeaParser 
{
public:
    NmeaParser(const std::string& filePath); 

private:
    //Func
    void ReadNmeaTextFileToVector(const std::string&  filePath);
    bool ValidateChecksum(const std::string& line);
    void InitHandlerFuncMap();
    bool HandleRMCSentence(const std::string& sentence);
    bool HandleGGASentence(const std::string& sentence);
    void ProcessAllLines();
    bool IsDuplicate(double lat, double lon);
    void AddValidNmeaToVec(const double lat, const double lon, const double speed = 0.0);
    void PrintGoogleUrls();
    
    //Members
    std::vector<std::string> m_linesVec;
    using HandlerFunc = std::function<bool(const std::string&)>;
    std::map<std::string, HandlerFunc> m_handlers;
    std::vector<gps_fix_t> m_validNmeaVec;
    double m_lastLat = 0.0;
    double m_lastLon = 0.0;
    bool m_hasLastPoint = false;

    // Supported NMEA sentence identifiers. 
    // Defined as constants to prevent magic strings and ensure compile-time validity.
    const char* SENTENCE_GPRMC = "GPRMC";
    const char* SENTENCE_GPGGA = "GPGGA";
};

#endif