#pragma once

#include <cstdint>
#include <memory>

#include "sdl_wrapper.h"

// Forward declaration
class InputRecorder;

// Controller button bit positions as expected by SLUG programs
namespace ControllerMask {
constexpr uint8_t RIGHT = 0x01;   // Bit 0
constexpr uint8_t LEFT = 0x02;    // Bit 1
constexpr uint8_t DOWN = 0x04;    // Bit 2
constexpr uint8_t UP = 0x08;      // Bit 3
constexpr uint8_t START = 0x10;   // Bit 4
constexpr uint8_t SELECT = 0x20;  // Bit 5
constexpr uint8_t B = 0x40;       // Bit 6
constexpr uint8_t A = 0x80;       // Bit 7
}  // namespace ControllerMask

class BananaController {
 private:
  uint8_t controllerState;
  std::shared_ptr<InputRecorder> inputRecorder;

 public:
  BananaController();

  // Process SDL key events and update controller state
  void processEvent(const SDL_Event& event);

  // Get the current controller state
  [[nodiscard]] uint8_t getState() const;

  // Set the input recorder
  void setInputRecorder(std::shared_ptr<InputRecorder> recorder);
};
