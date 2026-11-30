# Build: make      Run: ./chess      Clean: make clean
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic

chess: main.cpp piece.cpp attacks.cpp movegen.cpp types.hpp piece.hpp attacks.hpp movegen.hpp
	$(CXX) $(CXXFLAGS) -o chess main.cpp piece.cpp attacks.cpp movegen.cpp

clean:
	rm -f chess