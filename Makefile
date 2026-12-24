CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
SRC = $(wildcard src/*.cpp)

perpustakaan: $(SRC) $(wildcard src/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

run: perpustakaan
	./perpustakaan

clean:
	rm -f perpustakaan
