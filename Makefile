CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude

SRC = src/main.cpp \
      src/memory/memory.cpp \
      src/cache/cache.cpp

OUT = simulator

all: $(OUT)

$(OUT): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT)

run:
	./$(OUT) tests/test.txt

test1:
	./$(OUT) tests/test1.txt

test2:
	./$(OUT) tests/test2.txt

clean:
	rm -f $(OUT)
