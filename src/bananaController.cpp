#include "bananaController.h"

#include <iostream>

#include "common.h"

BananaController::BananaController() : controllerState(0) {
  // std::cout << "Controller initialized" << std::endl;
}

void BananaController::processEvent(const SDL_Event& event) {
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
          controllerState &= ~ControllerMask::A;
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

uint8_t BananaController::getState() const { return controllerState; }
