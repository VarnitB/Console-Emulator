#include "bananaConsole.h"
#include <chrono>
#include <iostream>
#include <thread>
#include <iomanip> // For std::setprecision
#include <sys/resource.h> // For memory usage (Linux)
#include "common.h"
#include "bananaGPU.h"

void BananaConsole::run() {
    this->useCPU().reset();
    const std::chrono::microseconds frameTime(FRAME_TIME_MICRO_S);
    bool running = true;

    int frameCount = 0;
    auto startTime = std::chrono::high_resolution_clock::now();
    bool printMetrics = false; // Toggle for printing metrics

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
                    printMetrics = !printMetrics; // Toggle the flag
                    if (printMetrics) {
                        std::cout << "Performance metrics will now be printed." << std::endl;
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
                std::chrono::duration_cast<std::chrono::microseconds>(frameEnd - frameStart);
            frameCount++;

            // Calculate and print performance metrics every second if enabled
            auto elapsedTime = std::chrono::duration_cast<std::chrono::seconds>(frameEnd - startTime);
            if (printMetrics && elapsedTime.count() >= 1) {
                // Calculate FPS
                double fps = static_cast<double>(frameCount) / elapsedTime.count();
                
                // Calculate CPU usage
                struct rusage usage;
                getrusage(RUSAGE_SELF, &usage);
                double cpuUsage = (usage.ru_utime.tv_sec + usage.ru_utime.tv_usec / 1e6) * 100.0 / elapsedTime.count();

                // Calculate memory usage
                size_t memoryUsage = usage.ru_maxrss; // in KB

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