CXX := g++
CXXFLAGS := -std=gnu++17 -O2 -pipe -static -s

all: code

code: main.cpp Role.hpp role_static.cpp
	$(CXX) $(CXXFLAGS) -o $@ main.cpp role_static.cpp

.PHONY: clean
clean:
	rm -f code
