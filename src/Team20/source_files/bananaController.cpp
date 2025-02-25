#include "bananaController.h"
#include <iostream>

BananaController::BananaController() : controllerState(0) {
    // Initialize all key states to false
    for (int i = 0; i < 8; i++) {
        keyStates[i] = false;
    }
}

BananaController::~BananaController() {
    // No cleanup needed
}

void BananaController::update() {
    // Update controller state based on key states
    controllerState = 0;
    
    if (keyStates[0]) controllerState |= CONTROLLER_A_MASK;
    if (keyStates[1]) controllerState |= CONTROLLER_B_MASK;
    if (keyStates[2]) controllerState |= CONTROLLER_SELECT_MASK;
    if (keyStates[3]) controllerState |= CONTROLLER_START_MASK;
    if (keyStates[4]) controllerState |= CONTROLLER_UP_MASK;
    if (keyStates[5]) controllerState |= CONTROLLER_DOWN_MASK;
    if (keyStates[6]) controllerState |= CONTROLLER_LEFT_MASK;
    if (keyStates[7]) controllerState |= CONTROLLER_RIGHT_MASK;
}

uint8_t BananaController::getState() const {
    return controllerState;
}

void BananaController::processEvent(const SDL_Event& event) {
    // Map keyboard keys to controller buttons
    if (event.type == SDL_KEYDOWN || event.type == SDL_KEYUP) {
        bool pressed = (event.type == SDL_KEYDOWN);
        
        switch (event.key.keysym.sym) {
            case SDLK_z:         // A button
                keyStates[0] = pressed;
                break;
            case SDLK_x:         // B button
                keyStates[1] = pressed;
                break;
            case SDLK_BACKSPACE: // SELECT button
                keyStates[2] = pressed;
                break;
            case SDLK_RETURN:    // START button
                keyStates[3] = pressed;
                break;
            case SDLK_UP:        // UP button
                keyStates[4] = pressed;
                break;
            case SDLK_DOWN:      // DOWN button
                keyStates[5] = pressed;
                break;
            case SDLK_LEFT:      // LEFT button
                keyStates[6] = pressed;
                break;
            case SDLK_RIGHT:     // RIGHT button
                keyStates[7] = pressed;
                break;
            default:
                break;
        }
        
        // Update the controller state after changing key states
        update();
    }
}
