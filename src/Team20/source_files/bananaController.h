#pragma once

#include <cstdint>
#include "sdl_wrapper.h"
#include "common.h"

class BananaController {
private:
    uint8_t controllerState;
    bool keyStates[8]; // For A, B, SELECT, START, UP, DOWN, LEFT, RIGHT

public:
    BananaController();
    ~BananaController();
    
    // Update controller state based on keyboard input
    void update();
    
    // Get the current controller state
    uint8_t getState() const;
    
    // Process SDL events
    void processEvent(const SDL_Event& event);
};
