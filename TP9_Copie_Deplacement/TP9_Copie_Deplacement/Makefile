CXX ?= g++
SRC := src/main.cpp
INCLUDE := -Iinclude
COMMON := -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow $(INCLUDE)
BUILD := build

.PHONY: all test test-copy-swap benchmark clean

all: $(BUILD)/tp9

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/tp9: $(SRC) include/tableau_notes.hpp | $(BUILD)
	$(CXX) $(COMMON) -O2 $(SRC) -o $@

$(BUILD)/tp9-sanitized: $(SRC) include/tableau_notes.hpp | $(BUILD)
	$(CXX) $(COMMON) -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer $(SRC) -o $@

$(BUILD)/tp9-copy-swap: $(SRC) include/tableau_notes.hpp | $(BUILD)
	$(CXX) $(COMMON) -O2 -DTABLEAU_NOTES_COPY_SWAP $(SRC) -o $@

test: $(BUILD)/tp9-sanitized
	./$(BUILD)/tp9-sanitized

test-copy-swap: $(BUILD)/tp9-copy-swap
	./$(BUILD)/tp9-copy-swap

benchmark: $(BUILD)/tp9
	./$(BUILD)/tp9 --bench

clean:
	rm -rf $(BUILD)
