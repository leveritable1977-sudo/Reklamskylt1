CXX       := g++
CXXFLAGS  := -std=c++17 -Wall -Wextra -Wpedantic -Iinclude
BUILD_DIR := build
TARGET    := $(BUILD_DIR)/reklamskylt

SRCS := src/main.cpp src/Kund.cpp src/Reklamskylt.cpp src/Meny.cpp
OBJS := $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD_DIR)/%.o: src/%.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)