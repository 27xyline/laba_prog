CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Werror -pedantic
SOURCES = src/main.cpp src/svg.cpp src/scenes.cpp
HEADERS = include/svg.hpp include/scenes.hpp
BUILD = build

all: $(BUILD)/svg_generator

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/svg_generator: $(SOURCES) $(HEADERS) | $(BUILD)
	$(CXX) $(CPPFLAGS) -Iinclude $(CXXFLAGS) $(SOURCES) -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
