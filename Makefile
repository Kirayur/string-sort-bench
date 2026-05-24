CXX      := g++
CXXFLAGS := -O2 -std=c++17 -Wall -Wextra -Isrc

SRC      := src/StringGenerator.cpp src/StringSortTester.cpp src/main.cpp
BIN      := bench

.PHONY: all clean run

all: $(BIN)

$(BIN): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(BIN)

run: $(BIN)
	./$(BIN) --step 100 --max 3000 --repeats 3 --out results.csv

clean:
	rm -f $(BIN) results.csv
