#include <chrono>
#include <iostream>
#include <thread>
#include <string>

#include "bananaConsole.h"

// How to RUN
// make
// ./build/banana games/flappy_bird.slug
// To record: ./build/banana games/flappy_bird.slug --record output.mp4

void printUsage(const char* programName) {
  std::cerr << "Usage: " << programName << " <path_to_slug_file> [options]" << std::endl;
  std::cerr << "Options:" << std::endl;
  std::cerr << "  --record <filename>  Record gameplay to video file" << std::endl;
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    printUsage(argv[0]);
    return 1;
  }

  std::string filePath = argv[1];
  std::string recordingFile = "";
  bool shouldRecord = false;
  
  // Parse command line arguments
  for (int i = 2; i < argc; i++) {
    std::string arg = argv[i];
    
    if (arg == "--record") {
      shouldRecord = true;
      if (i + 1 < argc) {
        recordingFile = argv[++i];
      } else {
        std::cerr << "Error: --record requires a filename" << std::endl;
        printUsage(argv[0]);
        return 1;
      }
    } else {
      std::cerr << "Unknown option: " << arg << std::endl;
      printUsage(argv[0]);
      return 1;
    }
  }

  BananaConsole console(filePath);
  
  // Start recording if requested
  if (shouldRecord) {
    std::cout << "Starting recording to " << recordingFile << std::endl;
    console.useGPU().startRecording(recordingFile);
  }
  
  // Run the emulator
  console.run();

  return 0;
}