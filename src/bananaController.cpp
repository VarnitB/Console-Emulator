#include "bananaController.h"

#include <iostream>

#include "common.h"
#include "inputRecorder.h"

BananaController::BananaController() : controllerState(0) {
  // Controller initialized
}

void BananaController::setInputRecorder(
    std::shared_ptr<InputRecorder> recorder) {
  inputRecorder = recorder;
}

void BananaController::processEvent(const SDL_Event& event) {
  switch (event.type) {
    case SDL_KEYDOWN:
      switch (event.key.keysym.sym) {
        case SDLK_UP:
          controllerState |= ControllerMask::UP;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyDown(ControllerMask::UP);
          }
          break;
        case SDLK_DOWN:
          controllerState |= ControllerMask::DOWN;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyDown(ControllerMask::DOWN);
          }
          break;
        case SDLK_LEFT:
          controllerState |= ControllerMask::LEFT;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyDown(ControllerMask::LEFT);
          }
          break;
        case SDLK_RIGHT:
          controllerState |= ControllerMask::RIGHT;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyDown(ControllerMask::RIGHT);
          }
          break;
        case SDLK_z:
          controllerState |= ControllerMask::B;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyDown(ControllerMask::B);
          }
          break;
        case SDLK_x:
          controllerState |= ControllerMask::A;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyDown(ControllerMask::A);
          }
          break;
        case SDLK_RETURN:
          controllerState |= ControllerMask::START;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyDown(ControllerMask::START);
          }
          break;
        case SDLK_RSHIFT:
          controllerState |= ControllerMask::SELECT;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyDown(ControllerMask::SELECT);
          }
          break;
      }
      break;

    case SDL_KEYUP:
      switch (event.key.keysym.sym) {
        case SDLK_UP:
          controllerState &= ~ControllerMask::UP;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyUp(ControllerMask::UP);
          }
          break;
        case SDLK_DOWN:
          controllerState &= ~ControllerMask::DOWN;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyUp(ControllerMask::DOWN);
          }
          break;
        case SDLK_LEFT:
          controllerState &= ~ControllerMask::LEFT;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyUp(ControllerMask::LEFT);
          }
          break;
        case SDLK_RIGHT:
          controllerState &= ~ControllerMask::RIGHT;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyUp(ControllerMask::RIGHT);
          }
          break;
        case SDLK_z:
          controllerState &= ~ControllerMask::B;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyUp(ControllerMask::B);
          }
          break;
        case SDLK_x:
          controllerState &= ~ControllerMask::A;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyUp(ControllerMask::A);
          }
          break;
        case SDLK_RETURN:
          controllerState &= ~ControllerMask::START;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyUp(ControllerMask::START);
          }
          break;
        case SDLK_RSHIFT:
          controllerState &= ~ControllerMask::SELECT;
          if (inputRecorder && inputRecorder->isRecordingActive()) {
            inputRecorder->recordKeyUp(ControllerMask::SELECT);
          }
          break;
      }
      break;
  }
}

uint8_t BananaController::getState() const { return controllerState; }
