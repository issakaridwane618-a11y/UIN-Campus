CXX ?= g++
COMMON := -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Iinclude
BUILD := build

.PHONY: all run test clean

all: $(BUILD)/matrice-demo

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/matrice-demo: src/matrice.cpp app/main.cpp include/matrice.hpp | $(BUILD)
	$(CXX) $(COMMON) -O2 src/matrice.cpp app/main.cpp -o $@

$(BUILD)/test-matrice: src/matrice.cpp tests/test_matrice.cpp include/matrice.hpp | $(BUILD)
	$(CXX) $(COMMON) -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer src/matrice.cpp tests/test_matrice.cpp -o $@

run: $(BUILD)/matrice-demo
	./$(BUILD)/matrice-demo

test: $(BUILD)/test-matrice
	./$(BUILD)/test-matrice

clean:
	rm -rf $(BUILD)
