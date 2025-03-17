#include "bananaConsole.h"

#include <sys/resource.h>  // For rusage

#include <chrono>
#include <iomanip>  // For std::setprecision
#include <iostream>
#include <thread>
#include <fstream>
#include <string>

#include "bananaGPU.h"
#include "common.h"

// Platform-independent function to get memory usage
size_t getCurrentMemoryUsage() {
#if defined(__linux__)
    // Linux implementation using /proc/self/status
    std::ifstream status("/proc/self/status");
    std::string line;
    size_t memoryUsage = 0;

    if (status.is_open()) {
        while (std::getline(status, line)) {
            if (line.find("VmRSS:") != std::string::npos) {
                // Extract the number value
                std::string valueStr = line.substr(line.find_first_of("0123456789"));
                memoryUsage = std::stoul(valueStr);
                break;
            }
        }
        status.close();
        return memoryUsage; // Already in KB
    }
    // Fall back to rusage if we can't read from /proc/self/status
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return static_cast<size_t>(usage.ru_maxrss);
#else
    // For macOS and other platforms, use rusage
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    // On macOS, ru_maxrss is in bytes, so convert to KB
    #ifdef __APPLE__
        return static_cast<size_t>(usage.ru_maxrss / 1024);
    #else
        return static_cast<size_t>(usage.ru_maxrss); // Already in KB on Linux
    #endif
#endif
}

void BananaConsole::run() {
  this->useCPU().reset();
  const std::chrono::microseconds frameTime(FRAME_TIME_MICRO_S);
  bool running = true;

  int frameCount = 0;
  auto startTime = std::chrono::high_resolution_clock::now();
  bool printMetrics = false;  // Toggle for printing metrics
  
  // Store previous CPU time values for delta calculation
  struct rusage prevUsage;
  getrusage(RUSAGE_SELF, &prevUsage);
  auto prevUserTime = prevUsage.ru_utime.tv_sec + prevUsage.ru_utime.tv_usec / 1e6;
  auto prevSysTime = prevUsage.ru_stime.tv_sec + prevUsage.ru_stime.tv_usec / 1e6;
  auto prevTime = std::chrono::high_resolution_clock::now();

  while (running) {
    try {
      auto frameStart = std::chrono::high_resolution_clock::now();

      // Unified event processing
      SDL_Event event;
      while (SDL_PollEvent(&event)) {
        // Process GPU events (Q key and window close)
        if (!this->useGPU().processEvent(event)) {
          running = false;
        }

        // Process controller inputs
        this->useCPU().getController().processEvent(event);

        // Toggle performance metrics on 'f' key press
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_f) {
          printMetrics = !printMetrics;  // Toggle the flag
          if (printMetrics) {
            std::cout << "Performance metrics will now be printed."
                      << std::endl;
          } else {
            std::cout << "Performance metrics will stop printing." << std::endl;
          }
        }
      }

      // Update game logic
      this->useCPU().loop();

      // Render graphics
      this->useGPU().render();

      // Maintain frame rate
      auto frameEnd = std::chrono::high_resolution_clock::now();
      auto frameDuration =
          std::chrono::duration_cast<std::chrono::microseconds>(frameEnd -
                                                                frameStart);
      frameCount++;

      // Calculate and print performance metrics every second if enabled
      auto elapsedTime = std::chrono::duration_cast<std::chrono::seconds>(
          frameEnd - startTime);
      if (printMetrics && elapsedTime.count() >= 1) {
        // Calculate FPS
        double fps = static_cast<double>(frameCount) / elapsedTime.count();

        // Calculate CPU usage for this interval only
        struct rusage currUsage;
        getrusage(RUSAGE_SELF, &currUsage);
        
        // Get current CPU times
        double currUserTime = currUsage.ru_utime.tv_sec + currUsage.ru_utime.tv_usec / 1e6;
        double currSysTime = currUsage.ru_stime.tv_sec + currUsage.ru_stime.tv_usec / 1e6;
        
        // Calculate real elapsed time
        auto currentTime = std::chrono::high_resolution_clock::now();
        double realElapsedSec = std::chrono::duration_cast<std::chrono::microseconds>(
            currentTime - prevTime).count() / 1e6;
            
        // Calculate CPU time used in this interval
        double userTimeDelta = currUserTime - prevUserTime;
        double sysTimeDelta = currSysTime - prevSysTime;
        double cpuTimeDelta = userTimeDelta + sysTimeDelta;
        
        // CPU usage percentage (can be >100% on multi-core systems)
        double cpuUsage = (cpuTimeDelta / realElapsedSec) * 100.0;
        
        // Store current values for next iteration
        prevUserTime = currUserTime;
        prevSysTime = currSysTime;
        prevTime = currentTime;

        // Get current memory usage
        size_t memoryUsage = getCurrentMemoryUsage();

        // Print metrics
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "FPS: " << fps << std::endl;
        std::cout << "CPU Usage: " << cpuUsage << "%" << std::endl;
        std::cout << "Memory Usage: " << memoryUsage << " KB" << std::endl;

        // Reset for the next second
        frameCount = 0;
        startTime = frameEnd;
      }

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