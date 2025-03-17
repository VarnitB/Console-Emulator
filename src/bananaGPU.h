#pragma once

#include <cstdint>
#include <SDL.h>
#include <string>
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

    // Start recording to the specified file
    void startRecording(const std::string& filename);
    
    // Check if recording is active
    bool isRecordingActive() const;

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

    // Video recording related members
    bool isRecording;
    std::string recordingFilename;
    FILE* ffmpegPipe;
    uint32_t frameCount;

    void initRecording(const std::string& filename);
    void recordFrame();
    void stopRecording();

    uint32_t colorToRGBA(const uint8_t color) const;
};