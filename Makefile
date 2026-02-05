# Compiler and Flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude

# OS Detection and Command Configuration
ifeq ($(OS),Windows_NT)
    RM = del /Q
    TARGET = LytxNmeaParser.exe
    # Use backslashes for object files in clean command if on Windows
    CLEAN_OBJS = src\*.o
else
    RM = rm -f
    TARGET = LytxNmeaParser
    CLEAN_OBJS = src/*.o
endif

# Project Structure
SRCS = src/main.cpp src/nmea_parser.cpp
OBJS = $(SRCS:.cpp=.o)

# Rules
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(CLEAN_OBJS) $(TARGET)

.PHONY: all clean