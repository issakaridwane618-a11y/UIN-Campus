CXX ?= g++
CPPFLAGS := -Iinclude
CXXFLAGS := -std=c++20 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -O2
BUILD_DIR := build
COMMON_SRC := src/notificateur.cpp

.PHONY: all test check clean

all: $(BUILD_DIR)/tp13_notifications

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/tp13_notifications: $(COMMON_SRC) src/main.cpp include/notificateur.hpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(COMMON_SRC) src/main.cpp -o $@

$(BUILD_DIR)/test_notificateur: $(COMMON_SRC) tests/test_notificateur.cpp include/notificateur.hpp | $(BUILD_DIR)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(COMMON_SRC) tests/test_notificateur.cpp -o $@

test: $(BUILD_DIR)/test_notificateur
	./$(BUILD_DIR)/test_notificateur

check: all test

clean:
	rm -rf $(BUILD_DIR)
