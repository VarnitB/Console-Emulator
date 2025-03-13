# Compiler
CXX = g++

SOURCES := $(shell find . -type f \( -name "*.cpp" -o -name "*.h" \))


# Get SDL2 flags from pkg-config
SDL_CFLAGS := $(shell pkg-config --cflags sdl2)
SDL_LIBS := $(shell pkg-config --libs sdl2)

# Compiler flags
CXXFLAGS = -Wall -Wextra -std=c++17 -O2 -Isrc $(SDL_CFLAGS)
LDFLAGS = $(SDL_LIBS)

# Directories
BUILD_DIR = build
SRC_DIR = src
GPU_DIR = $(SRC_DIR)/gpu

# Source and Object Files
SRC = $(wildcard $(SRC_DIR)/*.cpp) $(wildcard $(GPU_DIR)/*.cpp)
OBJ = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(filter $(SRC_DIR)/%.cpp, $(SRC))) \
      $(patsubst $(GPU_DIR)/%.cpp, $(BUILD_DIR)/gpu/%.o, $(filter $(GPU_DIR)/%.cpp, $(SRC)))
EXEC = $(BUILD_DIR)/banana

# Default target
all: build_dirs $(EXEC)

# Link the final executable
$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ) $(LDFLAGS)

# Compile source files in src directory
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | build_dirs
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile source files in gpu directory
$(BUILD_DIR)/gpu/%.o: $(GPU_DIR)/%.cpp | build_dirs
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Ensure build/ directories exist
build_dirs:
	mkdir -p $(BUILD_DIR)
	mkdir -p $(BUILD_DIR)/gpu

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)

# Run the program with a SLUG file
run: all
	$(EXEC) $(SLUG_FILE)

# Run the input test
run_input: all
	$(EXEC) ../../gpu/input.slug

# Run the image test
run_image: all
	$(EXEC) ../../gpu/image.slug

# Run the box test
run_box: all
	$(EXEC) ../../gpu/box.slug

format:
	clang-format ${SOURCES} -i --style=Google

verify-format:
	clang-format ${SOURCES} --dry-run --Werror --style=Google

report.pdf: report.md
	pandoc --from=markdown \
	          --to=latex \
	          --toc \
	          -o $@ $< \
	          --shift-heading-level-by=-1 \
	          --number-sections