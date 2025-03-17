#include <chrono>
#include <iostream>
#include <memory>
#include <string>
#include <thread>

#include "bananaConsole.h"
#include "inputRecorder.h"

// How to RUN
// make
// ./build/banana games/flappy_bird.slug
// To record: ./build/banana games/flappy_bird.slug --record output.mp4
// To record input: ./build/banana games/flappy_bird.slug --log-input inputs.txt

void printUsage(const char* programName) {
  std::cout << "Usage: " << programName << " <slug_file> [options]\n";
  std::cout << "Options:\n";
  std::cout << "  --record <output_file.mp4>    Record gameplay to MP4 video\n";
  std::cout << "  --log-input <output_file.txt>  Record user inputs with "
               "timestamps\n";
}

int main(int argc, char* argv[]) {
  if (argc < 2) {
    printUsage(argv[0]);
    return 1;
  }

  std::string slugFile = argv[1];
  std::string recordFile;
  std::string inputRecordFile;

  // Parse command line arguments
  for (int i = 2; i < argc; i++) {
    std::string arg = argv[i];
    if (arg == "--record" && i + 1 < argc) {
      recordFile = argv[++i];
    } else if (arg == "--log-input" && i + 1 < argc) {
      inputRecordFile = argv[++i];
    } else {
      std::cout << "Unknown option: " << arg << std::endl;
      printUsage(argv[0]);
      return 1;
    }
  }

  // Create the console
  BananaConsole console(slugFile);

  // Setup input recording if requested
  std::shared_ptr<InputRecorder> inputRecorder;
  if (!inputRecordFile.empty()) {
    inputRecorder = std::make_shared<InputRecorder>();
    if (!inputRecorder->startRecording(inputRecordFile)) {
      return 1;
    }
    console.useCPU().getController().setInputRecorder(inputRecorder);
  }

  // Setup video recording if requested
  if (!recordFile.empty()) {
    console.useGPU().startRecording(recordFile);
  }

  // Run the console
  console.run();

  // Save input recordings if active
  if (inputRecorder && inputRecorder->isRecordingActive()) {
    inputRecorder->saveRecording();
  }

  return 0;
}