CXX ?= g++
CPPFLAGS := -Iinclude
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -O2
SANFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer
BUILD_DIR := build
COMMON_SRC := src/departement.cpp

.PHONY: all run test check sanitize clean

all: $(BUILD_DIR)/tp14_departements

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/tp14_departements: $(COMMON_SRC) src/main.cpp include/departement.hpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(COMMON_SRC) src/main.cpp -o $@

$(BUILD_DIR)/test_departement: $(COMMON_SRC) tests/test_departement.cpp include/departement.hpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(COMMON_SRC) tests/test_departement.cpp -o $@

$(BUILD_DIR)/test_departement_san: $(COMMON_SRC) tests/test_departement.cpp include/departement.hpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(SANFLAGS) $(COMMON_SRC) tests/test_departement.cpp -o $@

run: all
	./$(BUILD_DIR)/tp14_departements

test: $(BUILD_DIR)/test_departement
	./$(BUILD_DIR)/test_departement

check: all test

sanitize: $(BUILD_DIR)/test_departement_san
	ASAN_OPTIONS=detect_leaks=1 ./$(BUILD_DIR)/test_departement_san

clean:
	rm -rf $(BUILD_DIR)
