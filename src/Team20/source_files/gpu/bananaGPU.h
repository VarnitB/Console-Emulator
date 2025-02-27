// src/Team20/source_files/bananaGPU.h
#pragma once

#include <cstdint>
#include <vector>

#include "../common.h"
#include "../sdl_wrapper.h"

class BananaMemory;

class BananaGPU {
 private:
  static constexpr uint16_t VRAM_BASE = 0x6100;
  static constexpr uint8_t COLOR_SCALE = 85;  // 255/3 for scaling colors

  BananaMemory* memory;
  SDL_Window* window;
  SDL_Renderer* renderer;
  SDL_Texture* texture;
  uint32_t
      pixels[DISPLAY_WIDTH * DISPLAY_HEIGHT];  // 64x60 display as specified

  const int displayWidth = DISPLAY_WIDTH;    // Width of the screen in pixels
  const int displayHeight = DISPLAY_HEIGHT;  // Height of the screen in pixels
  const int scale = DISPLAY_SCALE;           // Scale factor for display

  // Convert a 1-byte color to RGBA
  uint32_t colorToRGBA(const uint8_t color) const;

 public:
  BananaGPU();
  ~BananaGPU();

  void setMemory(BananaMemory* const mem);

  // Read VRAM from memory and update the frame buffer
  void updateFrameBuffer();

  // Render the frame buffer to the screen
  void render();

  // Handle SDL events
  bool processEvents();

  // Clear the frame buffer
  void clear();
};