#ifndef ROUTE_PARSER_H
#define ROUTE_PARSER_H

#include <string>
#include <vector>
#include <map>
//#include "gpsd.h"

class NmeaParser 
{
public:
    NmeaParser(const std::string& filePath); 

private:
    void ReadNmeaTextFileToVector(const std::string&  filePath);
    bool ValidateChecksum(const std::string& line);

    std::vector<std::string> m_linesVec;
};

#endif