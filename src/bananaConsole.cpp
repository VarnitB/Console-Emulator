#include "bananaConsole.h"

#include <chrono>
#include <iostream>
#include <thread>

#include "common.h"
#include "bananaGPU.h"

void BananaConsole::run() {
  this->useCPU().reset();

  // this->useLogger().log(LogLevel::ERROR, "inside run loop, SHOULD SHOW");


  // Target frame rate: 60 FPS
  const std::chrono::microseconds frameTime(
      FRAME_TIME_MICRO_S);  // ~16.667 ms per frame

  bool running = true;
  while (running) {
    try {
      auto frameStart = std::chrono::high_resolution_clock::now();

      // Process events and update controller, we first check if the user wants to exit
      // if not we assume they want to do controller input, SDLWinExit will call processEvent itself
      running = this->useCPU().SDLWinExit();

      // Run one iteration of the game loop
      this->useCPU().loop();

      // Render the frame
      this->useGPU().render();

      // Calculate time spent on this frame
      auto frameEnd = std::chrono::high_resolution_clock::now();
      auto frameDuration =
          std::chrono::duration_cast<std::chrono::microseconds>(frameEnd -
                                                                frameStart);

      // Sleep to maintain target frame rate if we finished early
      if (frameDuration < frameTime) {
        std::this_thread::sleep_for(frameTime - frameDuration);
      }
    } catch (const std::exception &e) {
      std::cerr << "Error in main loop: " << e.what() << std::endl;
      break;
    } catch (...) {
      std::cerr << "Unknown error in main loop" << std::endl;
      break;
    }
  }
}
