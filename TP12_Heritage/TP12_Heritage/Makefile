CXX ?= g++
COMMON := -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Iinclude
BUILD := build

.PHONY: all run test clean

all: $(BUILD)/monitorat

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/monitorat: src/monitorat.cpp app/main.cpp include/monitorat.hpp | $(BUILD)
	$(CXX) $(COMMON) -O2 src/monitorat.cpp app/main.cpp -o $@

$(BUILD)/test-monitorat: src/monitorat.cpp tests/test_monitorat.cpp include/monitorat.hpp | $(BUILD)
	$(CXX) $(COMMON) -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer src/monitorat.cpp tests/test_monitorat.cpp -o $@

run: $(BUILD)/monitorat
	./$(BUILD)/monitorat

test: $(BUILD)/test-monitorat
	./$(BUILD)/test-monitorat

clean:
	rm -rf $(BUILD)
