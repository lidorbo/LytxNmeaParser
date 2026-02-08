# Lytx NMEA GPS Parser

C++ NMEA sentence parser designed to extract navigation data (Latitude, Longitude, Speed) and populate standard `gpsd` data structures.

## 🚀 Features

- **Multi-Sentence Support**: Handles both `GPRMC` and `GPGGA` NMEA sentences.
- **Coordinate Conversion**: Converts NMEA DDMM.MMMM format to Decimal Degrees.
- **Data Deduplication**: Intelligent filtering of duplicate consecutive coordinates to reduce noise.
- **GPSD Integration**: Populates the industry-standard `struct gps_device_t` from `gpsd.h`.
- **Google Maps Integration**: Generates chunked Google Maps URLs for route visualization.
- **Debug Mode**: This project features a dynamic debug logging system. You can enable verbose output by setting the `debugMode` flag in the `NmeaUtils` class.

## 🛠 Project Structure

- `src/`: Implementation files (`.cpp`).
- `include/`: Header files (`.h` and the provided `gpsd.h`).
- `data/ sample.nmea`: Sample GPS data for testing.
- `Makefile`: Cross-platform build script (Windows/Linux).

## 🔨 Building and Running

### Prerequisites
- GCC/G++ compiler (supporting C++11).
- Make utility.

### Compilation
To build the project:
```bash
make

### Execution
The parser supports both default and custom input files:
Default Mode: Uses the sample file located at data/sample.nmea.

Bash
./LytxNmeaParser

Custom Path Mode: Pass a specific path to any NMEA text file as a command-line argument:
Bash
./LytxNmeaParser path/to/your_file.nmea