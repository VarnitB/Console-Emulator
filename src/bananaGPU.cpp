#include "bananaGPU.h"
#include <iostream>
#include <algorithm>
#include "bananaMemory.h"

BananaGPU::BananaGPU()
    : memory(nullptr), window(nullptr), renderer(nullptr), texture(nullptr), 
      isRecording(false), ffmpegPipe(nullptr), frameCount(0) {
    
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        std::cerr << "SDL init failed: " << SDL_GetError() << "\n";
        return;
    }

    // Create window
    window = SDL_CreateWindow("Banana GPU",
                             SDL_WINDOWPOS_CENTERED,
                             SDL_WINDOWPOS_CENTERED,
                             displayWidth * scale,
                             displayHeight * scale,
                             SDL_WINDOW_SHOWN);
    if (!window) {
        std::cerr << "Window creation failed: " << SDL_GetError() << "\n";
        return;
    }

    // Create renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cerr << "Renderer creation failed: " << SDL_GetError() << "\n";
        return;
    }

    // Create texture
    texture = SDL_CreateTexture(renderer,
                               SDL_PIXELFORMAT_RGBA8888,
                               SDL_TEXTUREACCESS_STREAMING,
                               displayWidth,
                               displayHeight);
    if (!texture) {
        std::cerr << "Texture creation failed: " << SDL_GetError() << "\n";
    }

    clear();
}

BananaGPU::~BananaGPU() {
    // Stop recording if active
    if (isRecording) {
        stopRecording();
    }
    
    if (texture) SDL_DestroyTexture(texture);
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

void BananaGPU::setMemory(BananaMemory* const mem) {
    memory = mem;
}

uint32_t BananaGPU::colorToRGBA(const uint8_t color) const {
    const uint8_t r = ((color >> 4) & 0x3) * 85;
    const uint8_t g = ((color >> 2) & 0x3) * 85;
    const uint8_t b = (color & 0x3) * 85;
    return (r << 24) | (g << 16) | (b << 8) | 0xFF;
}

void BananaGPU::updateFrameBuffer() {
    if (!memory) return;

    for (int y = 0; y < displayHeight; ++y) {
        for (int x = 0; x < displayWidth; ++x) {
            const int idx = y * displayWidth + x;
            pixels[idx] = colorToRGBA(memory->l8u(VRAM_BASE + idx));
        }
    }
}

void BananaGPU::render() {
    if (!renderer || !texture) return;

    updateFrameBuffer();

    if (blurEnabled) {
        applyGaussianBlur();
        SDL_UpdateTexture(texture, nullptr, blurPixels, displayWidth * sizeof(uint32_t));
    } else {
        SDL_UpdateTexture(texture, nullptr, pixels, displayWidth * sizeof(uint32_t));
    }

    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);
    
    if (isRecording) {
        recordFrame();
    }
}

bool BananaGPU::processEvent(const SDL_Event& event) {
    if (event.type == SDL_QUIT) return false;
    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_q) {
        toggleBlur();
    }
    return true; // Continue running
}

void BananaGPU::clear() {
    std::fill_n(pixels, displayWidth * displayHeight, 0xFF000000);
    std::fill_n(blurPixels, displayWidth * displayHeight, 0xFF000000);
}

void BananaGPU::applyGaussianBlur() {
    constexpr float kernel[5][5] = {
        {0.003f, 0.013f, 0.022f, 0.013f, 0.003f},
        {0.013f, 0.059f, 0.097f, 0.059f, 0.013f},
        {0.022f, 0.097f, 0.159f, 0.097f, 0.022f},
        {0.013f, 0.059f, 0.097f, 0.059f, 0.013f},
        {0.003f, 0.013f, 0.022f, 0.013f, 0.003f}
    };

    for (int y = 0; y < displayHeight; ++y) {
        for (int x = 0; x < displayWidth; ++x) {
            float r = 0, g = 0, b = 0;

            for (int ky = -2; ky <= 2; ++ky) {
                for (int kx = -2; kx <= 2; ++kx) {
                    const int sx = std::clamp(x + kx, 0, displayWidth - 1);
                    const int sy = std::clamp(y + ky, 0, displayHeight - 1);
                    const uint32_t color = pixels[sy * displayWidth + sx];

                    const float weight = kernel[ky + 2][kx + 2];
                    r += ((color >> 24) & 0xFF) * weight;
                    g += ((color >> 16) & 0xFF) * weight;
                    b += ((color >> 8) & 0xFF) * weight;
                }
            }

            blurPixels[y * displayWidth + x] =
                (static_cast<uint8_t>(r) << 24) |
                (static_cast<uint8_t>(g) << 16) |
                (static_cast<uint8_t>(b) << 8) | 0xFF;
        }
    }
}

void BananaGPU::toggleBlur() {
    blurEnabled = !blurEnabled;
}

void BananaGPU::renderBox(int x, int y, int width, int height) {
    const int startX = std::clamp(x, 0, displayWidth - 1);
    const int startY = std::clamp(y, 0, displayHeight - 1);
    const int endX = std::clamp(x + width, 0, displayWidth);
    const int endY = std::clamp(y + height, 0, displayHeight);

    for (int row = startY; row < endY; ++row) {
        for (int col = startX; col < endX; ++col) {
            const int idx = row * displayWidth + col;
            pixels[idx] = 0xFFFFFFFF; // White color
        }
    }
}

// Implementation of video recording methods
bool BananaGPU::isRecordingActive() const {
    return isRecording;
}

void BananaGPU::initRecording(const std::string& filename) {
    // Initialize recording variables
    isRecording = false;
    recordingFilename = filename;
    frameCount = 0;
    ffmpegPipe = nullptr;
    
    // Build FFmpeg command with appropriate parameters for high-quality MP4
    // Using BGRA pixel format to match SDL surface format
    char ffmpegCmd[512];
    snprintf(ffmpegCmd, sizeof(ffmpegCmd),
             "ffmpeg -y -f rawvideo -vcodec rawvideo -pix_fmt bgra "
             "-s %dx%d -r 30 -i - -c:v libx264 -preset medium -crf 18 "
             "-pix_fmt yuv420p %s",
             displayWidth * scale, displayHeight * scale, filename.c_str());
    
    std::cout << "FFmpeg command: " << ffmpegCmd << std::endl;
    
    // Open pipe to FFmpeg process
    ffmpegPipe = popen(ffmpegCmd, "w");
    
    if (!ffmpegPipe) {
        std::cerr << "Failed to start FFmpeg for recording" << std::endl;
        return;
    }
    
    isRecording = true;
    std::cout << "Started recording to " << filename << std::endl;
}

void BananaGPU::recordFrame() {
    if (!isRecording || !ffmpegPipe) {
        return;
    }
    
    // Create a surface from the renderer to capture the exact pixels being displayed
    SDL_Rect rect = {0, 0, displayWidth * scale, displayHeight * scale};
    SDL_Surface* surface = SDL_CreateRGBSurface(0, rect.w, rect.h, 32, 
                                              0x00FF0000, 
                                              0x0000FF00, 
                                              0x000000FF, 
                                              0xFF000000);
    
    if (!surface) {
        std::cerr << "Failed to create surface for recording: " << SDL_GetError() << std::endl;
        return;
    }
    
    // Read pixels from the renderer
    if (SDL_RenderReadPixels(renderer, &rect, surface->format->format, surface->pixels, surface->pitch) != 0) {
        std::cerr << "Failed to read pixels from renderer: " << SDL_GetError() << std::endl;
        SDL_FreeSurface(surface);
        return;
    }
    
    // Write the frame data to the FFmpeg pipe
    fwrite(surface->pixels, 1, surface->pitch * surface->h, ffmpegPipe);
    
    // Clean up
    SDL_FreeSurface(surface);
    frameCount++;
}

void BananaGPU::stopRecording() {
    if (!isRecording || !ffmpegPipe) {
        return;
    }
    
    // Close the pipe to FFmpeg
    pclose(ffmpegPipe);
    ffmpegPipe = nullptr;
    isRecording = false;
    
    std::cout << "Stopped recording. Saved " << frameCount << " frames to " 
              << recordingFilename << std::endl;
}

void BananaGPU::startRecording(const std::string& filename) {
    if (isRecording) {
        stopRecording();
    }
    
    initRecording(filename);
}