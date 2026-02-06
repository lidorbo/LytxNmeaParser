#include <iostream>
#include <iomanip>
#include "nmea_parser.h"

/************************************************* 
 Useing https://nmeagen.org/ to create NMEA file
**************************************************/

int main(int argc, char* argv[]) 
{
    std::string filePath;

    if (argc < 2) {
        // Default file path
        filePath = "data/sample.nmea"; 
        std::cout << "--> No input file provided. Using default: " << filePath << std::endl;
    }    
    else {
        filePath = argv[1];
    }
    
    NmeaParser np(filePath);

    return 0;
}