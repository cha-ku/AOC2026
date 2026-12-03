CXX      := clang++
CXXFLAGS := -std=c++26 -Wall -Wextra -Wpedantic -O2
SRC_DIR  := src
BUILD    := build

# Only steps that read headers or link need libc++; compiling a .pcm to a .o
# does neither, and clang warns if it is passed there.
STDLIB   := -stdlib=libc++

# Look up `import X;` as $(BUILD)/X.pcm
CXXFLAGS += -fprebuilt-module-path=$(BUILD)

SOURCES  := $(wildcard $(SRC_DIR)/day*.cpp)
TARGETS  := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD)/%,$(SOURCES))

# Each module is built in two steps: source -> .pcm (read by the compiler and
# clangd on `import`), then .pcm -> .o (linked into every program).
# `import std;` comes from libc++
STD_SRC  := /usr/share/libc++/v1/std.cppm
STD_PCM  := $(BUILD)/std.pcm
STD_OBJ  := $(BUILD)/std.o

# Shared `import aoc;` module
AOC_SRC  := $(SRC_DIR)/aoc.cppm
AOC_PCM  := $(BUILD)/aoc.pcm
AOC_OBJ  := $(BUILD)/aoc.o

.PHONY: all clean

all: $(TARGETS)

$(BUILD):
	mkdir -p $@

#$(STD_PCM): $(STD_SRC) | $(BUILD)
#	$(CXX) $(CXXFLAGS) -Wno-reserved-module-identifier --precompile $< -o $@

$(STD_PCM): $(STD_SRC) | $(BUILD)
	$(CXX) $(CXXFLAGS) $(STDLIB) --precompile $< -o $@

$(AOC_PCM): $(AOC_SRC) $(STD_PCM) | $(BUILD)
	$(CXX) $(CXXFLAGS) $(STDLIB) --precompile -x c++-module $< -o $@

$(BUILD)/%.o: $(BUILD)/%.pcm
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Each dayNN binary depends on its .cpp and, if present, its .hpp
.SECONDEXPANSION:
$(BUILD)/%: $(SRC_DIR)/%.cpp $$(wildcard $(SRC_DIR)/%.hpp) $(AOC_PCM) $(STD_PCM) $(AOC_OBJ) $(STD_OBJ) | $(BUILD)
	$(CXX) $(CXXFLAGS) $(STDLIB) $< $(AOC_OBJ) $(STD_OBJ) -o $@

clean:
	rm -rf $(BUILD)
