# # Compiler
# CXX = g++

# # Compiler flags
# CXXFLAGS = -Wall -Wextra -std=c++17 -O2

# # Directories
# BUILD_DIR = build
# SRC_DIR = .

# # Source and Object Files
# SRC = main.cpp bananaMemory.cpp bananaCPU.cpp
# OBJ = $(SRC:%.cpp=$(BUILD_DIR)/%.o)
# EXEC = $(BUILD_DIR)/banana

# # Default target
# all: build_dirs $(EXEC)

# # Link the final executable
# $(EXEC): $(OBJ)
# 	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

# # Compile source files
# $(BUILD_DIR)/%.o: %.cpp | build_dirs
# 	$(CXX) $(CXXFLAGS) -I$(SRC_DIR) -c $< -o $@

# # Ensure build/ directory exists
# build_dirs:
# 	mkdir -p $(BUILD_DIR)

# # Clean build artifacts
# clean:
# 	rm -rf $(BUILD_DIR)

# # Run the program wi



# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -Wall -Wextra -std=c++17 -O2

# Directories
BUILD_DIR = build
SRC_DIR = source_files

# Source and Object Files
SRC = $(wildcard $(SRC_DIR)/*.cpp)
OBJ = $(patsubst $(SRC_DIR)/%.cpp, $(BUILD_DIR)/%.o, $(SRC))
EXEC = $(BUILD_DIR)/banana

# Default target
all: build_dirs $(EXEC)

# Link the final executable
$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

# Compile source files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | build_dirs
	$(CXX) $(CXXFLAGS) -I$(SRC_DIR) -c $< -o $@

# Ensure build/ directory exists
build_dirs:
	mkdir -p $(BUILD_DIR)

# Clean build artifacts
clean:
	rm -rf $(BUILD_DIR)
