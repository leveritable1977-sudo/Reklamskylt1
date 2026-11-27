CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic
BUILD_DIR := build
TARGET := $(BUILD_DIR)/reklamskylt
SRC := Customer.cpp

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC) | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)