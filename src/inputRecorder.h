#pragma once

#include <chrono>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include "bananaController.h"

class InputRecorder {
private:
    std::ofstream outputFile;
    std::chrono::time_point<std::chrono::high_resolution_clock> startTime;
    std::map<double, std::vector<std::string>> inputEvents;
    bool isRecording;
    
    // Helper function to convert controller mask to readable button name
    static std::string getButtonName(uint8_t mask);

public:
    InputRecorder();
    ~InputRecorder();
    
    // Initialize recording to the specified file
    bool startRecording(const std::string& filename);
    
    // Record a key press event with timestamp
    void recordKeyDown(uint8_t mask);
    
    // Record a key release event with timestamp
    void recordKeyUp(uint8_t mask);
    
    // Check if recording is active
    bool isRecordingActive() const { return isRecording; }
    
    // Save the recorded data to the output file
    void saveRecording();
};
