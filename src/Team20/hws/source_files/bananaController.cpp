#include "bananaController.h"
#include <iostream>
#include "common.h"

BananaController::BananaController() : controllerState(0), previousState(0) {
  std::cout << "Controller initialized with enhanced press detection" << std::endl;
}

void BananaController::processEvent(const SDL_Event& event) {
  // Store the previous state before processing the new event
  previousState = controllerState;
  
  switch (event.type) {
    case SDL_KEYDOWN:
      switch (event.key.keysym.sym) {
        case SDLK_UP:
          controllerState |= ControllerMask::UP;
          break;
        case SDLK_DOWN:
          controllerState |= ControllerMask::DOWN;
          break;
        case SDLK_LEFT:
          controllerState |= ControllerMask::LEFT;
          break;
        case SDLK_RIGHT:
          controllerState |= ControllerMask::RIGHT;
          break;
        case SDLK_z:
          controllerState |= ControllerMask::B;
          break;
        case SDLK_x:
          // If the A button wasn't pressed before, mark it as newly pressed
          if (!(previousState & ControllerMask::A)) {
            std::cout << "X key newly pressed" << std::endl;
          }
          controllerState |= ControllerMask::A;
          break;
        case SDLK_RETURN:
          controllerState |= ControllerMask::START;
          break;
        case SDLK_RSHIFT:
          controllerState |= ControllerMask::SELECT;
          break;
      }
      break;

    case SDL_KEYUP:
      switch (event.key.keysym.sym) {
        case SDLK_UP:
          controllerState &= ~ControllerMask::UP;
          break;
        case SDLK_DOWN:
          controllerState &= ~ControllerMask::DOWN;
          break;
        case SDLK_LEFT:
          controllerState &= ~ControllerMask::LEFT;
          break;
        case SDLK_RIGHT:
          controllerState &= ~ControllerMask::RIGHT;
          break;
        case SDLK_z:
          controllerState &= ~ControllerMask::B;
          break;
        case SDLK_x:
          // When releasing X, ensure we clear the A button state
          // This is crucial for detecting subsequent presses
          controllerState &= ~ControllerMask::A;
          std::cout << "X key released" << std::endl;
          break;
        case SDLK_RETURN:
          controllerState &= ~ControllerMask::START;
          break;
        case SDLK_RSHIFT:
          controllerState &= ~ControllerMask::SELECT;
          break;
      }
      break;
  }
}

uint8_t BananaController::getState() const {
  return controllerState;
}