#include "inputRecorder.h"
#include <iostream>
#include <iomanip>

InputRecorder::InputRecorder() : isRecording(false) {}

InputRecorder::~InputRecorder() {
    if (isRecording) {
        saveRecording();
    }
}

bool InputRecorder::startRecording(const std::string& filename) {
    outputFile.open(filename);
    
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open input recording file: " << filename << std::endl;
        return false;
    }
    
    std::cout << "Recording inputs to: " << filename << std::endl;
    startTime = std::chrono::high_resolution_clock::now();
    isRecording = true;
    return true;
}

std::string InputRecorder::getButtonName(uint8_t mask) {
    switch (mask) {
        case ControllerMask::RIGHT:  return "RIGHT";
        case ControllerMask::LEFT:   return "LEFT";
        case ControllerMask::DOWN:   return "DOWN";
        case ControllerMask::UP:     return "UP";
        case ControllerMask::START:  return "START";
        case ControllerMask::SELECT: return "SELECT";
        case ControllerMask::B:      return "B";
        case ControllerMask::A:      return "A";
        default:                     return "UNKNOWN";
    }
}

void InputRecorder::recordKeyDown(uint8_t mask) {
    if (!isRecording) return;
    
    auto now = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = now - startTime;
    double timestamp = elapsed.count();
    
    inputEvents[timestamp].push_back("PRESS " + getButtonName(mask));
}

void InputRecorder::recordKeyUp(uint8_t mask) {
    if (!isRecording) return;
    
    auto now = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = now - startTime;
    double timestamp = elapsed.count();
    
    inputEvents[timestamp].push_back("RELEASE " + getButtonName(mask));
}

void InputRecorder::saveRecording() {
    if (!isRecording || !outputFile.is_open()) {
        return;
    }
    
    outputFile << "INPUT RECORDING SESSION\n";
    outputFile << "======================\n\n";
    
    double lastSecond = -1;
    
    for (const auto& entry : inputEvents) {
        double timestamp = entry.first;
        int currentSecond = static_cast<int>(timestamp);
        
        // Print a new second header when we cross into a new second
        if (currentSecond > lastSecond) {
            if (lastSecond != -1) {
                outputFile << "\n";
            }
            outputFile << "Second " << currentSecond << ":\n";
            outputFile << "---------\n";
            lastSecond = currentSecond;
        }
        
        // Format with 3 decimal places for millisecond precision
        outputFile << "[" << std::fixed << std::setprecision(3) << timestamp << "] ";
        
        for (const auto& action : entry.second) {
            outputFile << action << "\n";
        }
    }
    
    std::cout << "Saved input recording." << std::endl;
    outputFile.close();
    isRecording = false;
}
