#include <chrono>
#include <iostream>
#include <thread>

#include "bananaConsole.h"

// How to RUN
// make
// ./build/banana

int main(int argc, char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <path_to_slug_file>" << std::endl;
    return 1;
  }

  std::string filePath = argv[1];
  std::cout << "Loading SLUG file: " << filePath << std::endl;

  BananaConsole c(filePath);

  std::cout << "Initializing CPU..." << std::endl;
  c.useCPU().reset();

  // Target frame rate: 60 FPS
  const std::chrono::microseconds frameTime(16667);  // ~16.667 ms per frame

  bool running = true;
  while (running) {
    try {
      auto frameStart = std::chrono::high_resolution_clock::now();

      // Process events and update controller
      running = c.useCPU().processEvents();

      // Run one iteration of the game loop
      c.useCPU().loop();

      // Render the frame
      c.useGPU().render();

      // Calculate time spent on this frame
      auto frameEnd = std::chrono::high_resolution_clock::now();
      auto frameDuration =
          std::chrono::duration_cast<std::chrono::microseconds>(frameEnd -
                                                                frameStart);

      // Sleep to maintain target frame rate if we finished early
      if (frameDuration < frameTime) {
        std::this_thread::sleep_for(frameTime - frameDuration);
      }
    } catch (const std::exception& e) {
      std::cerr << "Error in main loop: " << e.what() << std::endl;
      break;
    } catch (...) {
      std::cerr << "Unknown error in main loop" << std::endl;
      break;
    }
  }

  return 0;
}