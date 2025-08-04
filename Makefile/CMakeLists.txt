# Makefile at project root

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude
SRC = core/cpu_monitor.cpp core/system_monitor.cpp
OUT = dataprobe

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
