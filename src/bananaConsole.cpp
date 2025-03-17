#include "bananaConsole.h"
#include <chrono>
#include <iostream>
#include <thread>
#include "common.h"
#include "bananaGPU.h"

void BananaConsole::run() {
    this->useCPU().reset();
    const std::chrono::microseconds frameTime(FRAME_TIME_MICRO_S);
    bool running = true;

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
            }

            // Update game logic
            this->useCPU().loop();

            // Render graphics
            this->useGPU().render();

            // Maintain frame rate
            auto frameEnd = std::chrono::high_resolution_clock::now();
            auto frameDuration = 
                std::chrono::duration_cast<std::chrono::microseconds>(frameEnd - frameStart);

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