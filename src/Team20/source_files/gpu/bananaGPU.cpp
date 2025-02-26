#include "bananaGPU.h"
#include "../bananaMemory.h"
#include <iostream>

BananaGPU::BananaGPU() : memory(nullptr), window(nullptr), renderer(nullptr), texture(nullptr) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return;
    }

    // Create window
    window = SDL_CreateWindow("Banana CPU Emulator", 
                              SDL_WINDOWPOS_UNDEFINED, 
                              SDL_WINDOWPOS_UNDEFINED, 
                              displayWidth * scale, 
                              displayHeight * scale, 
                              SDL_WINDOW_SHOWN);
    
    if (!window) {
        std::cerr << "Window could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return;
    }

    // Create renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Renderer could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return;
    }

    // Create texture
    texture = SDL_CreateTexture(renderer, 
                               SDL_PIXELFORMAT_RGBA8888, 
                               SDL_TEXTUREACCESS_STREAMING, 
                               displayWidth, 
                               displayHeight);
    
    if (!texture) {
        std::cerr << "Texture could not be created! SDL_Error: " << SDL_GetError() << std::endl;
        return;
    }

    // Clear pixels
    clear();
}

BananaGPU::~BananaGPU() {
    // Clean up SDL resources
    if (texture) {
        SDL_DestroyTexture(texture);
    }
    if (renderer) {
        SDL_DestroyRenderer(renderer);
    }
    if (window) {
        SDL_DestroyWindow(window);
    }
    SDL_Quit();
}

void BananaGPU::setMemory(BananaMemory* mem) {
    memory = mem;
}

uint32_t BananaGPU::colorToRGBA(uint8_t color) const {
    // Extract RGB components from the color byte
    // Bits 5-4: Red (0-3)
    // Bits 3-2: Green (0-3)
    // Bits 1-0: Blue (0-3)
    uint8_t red = ((color >> 4) & 0x3) * 85;    // Scale 0-3 to 0-255
    uint8_t green = ((color >> 2) & 0x3) * 85;  // Scale 0-3 to 0-255
    uint8_t blue = (color & 0x3) * 85;          // Scale 0-3 to 0-255
    
    // Create RGBA value (full alpha)
    return (red << 24) | (green << 16) | (blue << 8) | 0xFF;
}

void BananaGPU::updateFrameBuffer() {
    if (!memory) return;
    
    // Read VRAM and update the frame buffer
    for (int y = 0; y < displayHeight; y++) {
        for (int x = 0; x < displayWidth; x++) {
            // Calculate pixel address in VRAM
            int pixel_index = x + (y * displayWidth);
            uint16_t vram_addr = 0x6100 + pixel_index;
            
            // Read the color byte from memory
            uint8_t color_byte = memory->l8u(vram_addr);
            
            // Convert to RGBA and store in pixel buffer
            pixels[pixel_index] = colorToRGBA(color_byte);
        }
    }
}

void BananaGPU::render() {
    if (!renderer || !texture) return;
    
    // Update the frame buffer from VRAM
    updateFrameBuffer();
    
    // Update texture with pixel data
    SDL_UpdateTexture(texture, NULL, pixels, displayWidth * sizeof(uint32_t));
    
    // Clear renderer
    SDL_RenderClear(renderer);
    
    // Render texture to screen
    SDL_RenderCopy(renderer, texture, NULL, NULL);
    
    // Update screen
    SDL_RenderPresent(renderer);
}

bool BananaGPU::processEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            return false;  // Signal to quit
        }
    }
    return true;  // Continue running
}

void BananaGPU::clear() {
    // Clear pixel buffer
    for (int i = 0; i < displayWidth * displayHeight; i++) {
        pixels[i] = 0xFF000000;  // Black with full alpha
    }
}
