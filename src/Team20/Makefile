CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2
BUILD_DIR = build
SRC_DIR = cpu
SRC = Banana.cpp $(SRC_DIR)/cpu.cpp $(SRC_DIR)/MemoryBuffer.cpp
OBJ = $(SRC:%.cpp=$(BUILD_DIR)/%.o)
EXEC = $(BUILD_DIR)/Banana

all: build_dirs $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

# Compile C++ files in root
$(BUILD_DIR)/%.o: %.cpp | build_dirs
	$(CXX) $(CXXFLAGS) -I$(SRC_DIR) -c $< -o $@

# Compile C++ files in cpu directory
$(BUILD_DIR)/cpu/%.o: $(SRC_DIR)/%.cpp | build_dirs
	$(CXX) $(CXXFLAGS) -I$(SRC_DIR) -c $< -o $@

# Ensure build/ and build/cpu/ exist
build_dirs:
	mkdir -p $(BUILD_DIR)/cpu

clean:
	rm -rf $(BUILD_DIR)

run: $(EXEC)
	$(EXEC) hws/hello_world1.slug
