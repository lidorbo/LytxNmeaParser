# Compiler and Flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -Iinclude

# OS Detection and Command Configuration
ifeq ($(OS),Windows_NT)
    RM = del /Q
    TARGET = LytxNmeaParser.exe
    CLEAN_OBJS = src\*.o
else
    RM = rm -f
    TARGET = LytxNmeaParser
    CLEAN_OBJS = src/*.o
endif

# Project Structure
SRCS = src/main.cpp src/nmea_parser.cpp src/nmea_utils.cpp
OBJS = $(SRCS:.cpp=.o)

# Rules
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

# This rule automatically handles the compilation of each .cpp to .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	$(RM) $(CLEAN_OBJS) $(TARGET)

.PHONY: all clean