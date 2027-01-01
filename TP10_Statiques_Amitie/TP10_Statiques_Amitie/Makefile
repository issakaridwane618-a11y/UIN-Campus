CXX ?= g++
COMMON := -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Iinclude
BUILD := build

.PHONY: all run test clean

all: $(BUILD)/examen

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/examen: src/examen.cpp app/main.cpp include/examen.hpp | $(BUILD)
	$(CXX) $(COMMON) -O2 src/examen.cpp app/main.cpp -o $@

$(BUILD)/test-examen: src/examen.cpp tests/test_examen.cpp include/examen.hpp | $(BUILD)
	$(CXX) $(COMMON) -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer src/examen.cpp tests/test_examen.cpp -o $@

run: $(BUILD)/examen
	./$(BUILD)/examen

test: $(BUILD)/test-examen
	./$(BUILD)/test-examen

clean:
	rm -rf $(BUILD)
