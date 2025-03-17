#pragma once

#include <cstdint>
#include <SDL2/SDL.h>
#include "bananaMemory.h"

class BananaMemory;

class BananaGPU {
public:
    BananaGPU();
    ~BananaGPU();

    void setMemory(BananaMemory* const mem);
    void updateFrameBuffer();
    void render();
    bool processEvent(const SDL_Event& event); // Changed to process single event
    void clear();
    void renderBox(int x, int y, int width, int height);
    void applyGaussianBlur();
    void toggleBlur();

private:
    static constexpr uint16_t VRAM_BASE = 0x6100;
    static constexpr int displayWidth = 64;
    static constexpr int displayHeight = 60;
    static constexpr int scale = 10;

    BananaMemory* memory;
    SDL_Window* window;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
    uint32_t pixels[64 * 60];
    uint32_t blurPixels[64 * 60];
    bool blurEnabled = false;

    uint32_t colorToRGBA(const uint8_t color) const;
};