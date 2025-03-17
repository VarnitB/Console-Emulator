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

// Enhanced memory usage tracking
size_t getCurrentMemoryUsage() {
#if defined(__linux__)
    // Linux implementation using /proc/self/status with more memory metrics
    std::ifstream status("/proc/self/status");
    std::string line;
    size_t vmpeak = 0;  // Peak virtual memory size
    size_t vmsize = 0;  // Current virtual memory size
    size_t vmrss = 0;   // Resident set size (physical memory)
    size_t vmdata = 0;  // Data segment size

    if (status.is_open()) {
        while (std::getline(status, line)) {
            if (line.find("VmRSS:") != std::string::npos) {
                std::string valueStr = line.substr(line.find_first_of("0123456789"));
                vmrss = std::stoul(valueStr);
            } else if (line.find("VmSize:") != std::string::npos) {
                std::string valueStr = line.substr(line.find_first_of("0123456789"));
                vmsize = std::stoul(valueStr);
            } else if (line.find("VmData:") != std::string::npos) {
                std::string valueStr = line.substr(line.find_first_of("0123456789"));
                vmdata = std::stoul(valueStr);
            }
        }
        status.close();
        
        // We could choose which value to return based on what's most informative
        // VmData might show more changes during runtime than VmRSS
        return vmdata > 0 ? vmdata : vmrss; // Return data segment size or RSS in KB
    }
    
    // Fall back to rusage
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    return static_cast<size_t>(usage.ru_maxrss);
#else
    // For macOS, attempt to get more detailed memory info
    struct rusage usage;
    getrusage(RUSAGE_SELF, &usage);
    
    #ifdef __APPLE__
        // On macOS, try to get more detailed info
        // ru_maxrss gives peak resident memory in bytes on macOS
        size_t memoryUsage = usage.ru_maxrss / 1024; // Convert to KB
        
        // You might also add the current memory allocation if you're using
        // a memory management system with tracking capabilities
        
        return memoryUsage;
    #else
        return static_cast<size_t>(usage.ru_maxrss);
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
        
        // Format memory display - convert to MB if over 1024 KB
        std::string memoryUnit = "KB";
        double displayMemory = static_cast<double>(memoryUsage);
        if (displayMemory > 1024) {
            displayMemory /= 1024.0;
            memoryUnit = "MB";
        }

        // Print metrics with improved memory display
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "FPS: " << fps << std::endl;
        std::cout << "CPU Usage: " << cpuUsage << "%" << std::endl;
        std::cout << "Memory Usage: " << displayMemory << " " << memoryUnit << std::endl;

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