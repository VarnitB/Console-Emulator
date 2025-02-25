cmake_minimum_required(VERSION 3.10)
project(BananaCPU VERSION 1.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_OSX_ARCHITECTURES "arm64")

# Explicitly set SDL2 path for Apple Silicon
set(SDL2_DIR "/opt/homebrew/Cellar/sdl2/2.32.0/lib/cmake/SDL2")

# Find SDL2 package
find_package(SDL2 REQUIRED)

# Debugging output to verify SDL2 paths
message(STATUS "Using SDL2 include directory: ${SDL2_INCLUDE_DIRS}")
message(STATUS "Using SDL2 library: ${SDL2_LIBRARIES}")

# Include directories
include_directories(source_files ${SDL2_INCLUDE_DIRS})

# Source files
file(GLOB SRC_FILES 
    source_files/*.cpp
    source_files/gpu/*.cpp
)

# Define executable
add_executable(banana ${SRC_FILES})

# Link SDL2 library
target_link_libraries(banana ${SDL2_LIBRARIES})

# Add custom targets for running the tests
add_custom_target(run_input
    COMMAND banana ../../gpu/input.slug
    DEPENDS banana
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_target(run_image
    COMMAND banana ../../gpu/image.slug
    DEPENDS banana
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_target(run_box
    COMMAND banana ../../gpu/box.slug
    DEPENDS banana
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
)
