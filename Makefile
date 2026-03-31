CXX := g++
CXXFLAGS := -std=gnu++17 -O2 -pipe -static -s

all: code

code: main.cpp Role.hpp
	$(CXX) $(CXXFLAGS) -o $@ main.cpp

.PHONY: clean
clean:
	rm -f code

