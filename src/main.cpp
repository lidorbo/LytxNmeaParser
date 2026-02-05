#include <iostream>
#include <iomanip>
//#include <nmea_parser.h>

int main(int argc, char* argv[]) 
{
   
   std::cout << " Test!!!" ;

  /*if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <input.nmea>" << std::endl;
        return 1;
    }

    RouteParser parser;
    std::vector<gps_data_t> route = parser.parseFile(argv[1]);

    // 1. Structured Output (JSON)
    std::cout << "[\n";
    for (size_t i = 0; i < route.size(); ++i) {
        std::cout << std::fixed << std::setprecision(6)
                  << "  {\"lat\": " << route[i].latitude 
                  << ", \"lon\": " << route[i].longitude 
                  << ", \"speed\": " << route[i].speed << "}" 
                  << (i < route.size() - 1 ? "," : "") << "\n";
    }
    std::cout << "]\n";

    // 2. Google Maps URL
    if (!route.empty()) {
        std::cout << "\nGoogle Maps URL:\nhttps://www.google.com/maps/dir/";
        for (const auto& p : route) {
            std::cout << p.latitude << "," << p.longitude << "/";
        }
        std::cout << "\n";
    }

    return 0;*/  
}