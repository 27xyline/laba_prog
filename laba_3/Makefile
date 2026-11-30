CXX ?= c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Werror -pedantic

SOURCES = src/main.cpp src/image.cpp src/graphics.cpp src/truchet.cpp
HEADERS = include/image.hpp include/graphics.hpp include/truchet.hpp
BUILD = build

all: $(BUILD)/raster

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/raster: $(SOURCES) $(HEADERS) | $(BUILD)
	$(CXX) $(CPPFLAGS) -Iinclude $(CXXFLAGS) $(SOURCES) -o $@

clean:
	rm -rf $(BUILD)

.PHONY: all clean
