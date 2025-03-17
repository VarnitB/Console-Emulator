# Banana Console Project Report

## Project Overview

**Project Name:** Banana Console  
**Course:** CSE111  
**Team Members:**

- Prasanth Dendukuri
- Jaskaran Singh
- Kevin Korukonda
- Pranav Purathepparambil
- Varnit Balivada

---

## Introduction

The Banana Console is a compact C++ console emulator created for CSE111, designed to highlight core systems concepts like CPU instruction processing, memory management, hardware-accelerated rendering, and user input handling. Organized into distinct modules—CPU, Memory, GPU, and a Controller—the console emulates real-time operation via an event loop driven by SDL, ensuring responsiveness and consistent frame rendering. This structured approach allowed us to explore file I/O, and modular software design techniques, reinforcing key programming principles within an approachable, self-contained project.

Challenges we faced and how we overcame them:

- We found it very difficult to get started with the project as we kept running into various issues with how to structure the CPU. We were able to get some guidance from the TA to help us fix our issues. THis also came with gaining a better understanding of core features like the setup and loop functions.

---

## Summary of Team Contributions

Each member contributed significantly to the success of this project.

### **Prasanth Dendukuri**

- Implemented the GPU architecture through `bananaGPU.cpp` and `bananaGPU.h`, establishing the core rendering pipeline for the console with SDL integration
- Built the rendering system that handles various SLUG files (input.slug, box.slug, snake.slug) and displays them on screen with proper scaling
- Added the extra screen recording feature using FFmpeg integration that captures gameplay in MP4 format

### **Jaskaran Singh**

- GPU Framework Development: Collaborated with Prasanth on the initial GPU framework, refining the implementation and fixing a critical CPU program counter error affecting GPU operation.
- Controller Debugging: Debugged and fixed the controller implementation, resolving the 'A' key functionality issue that was critical for game interaction.
- Image Loading Enhancement: Fixed GPU issues to correctly load VRAM from image.slug files, ensuring proper display of graphical assets for Check-In 2.
- Snake Game Optimization: Updated CPU instruction handling (R-type and ADDI functions) to fix a game-breaking bug where the snake would pause upon eating food.
- Input Logger Feature: Developed an extra feature that tracks user inputs with timestamps, creating a detailed log file activated via command-line flag.
- Performance Metrics Enhancement: Improved Varnit's performance tracker by fixing CPU percentage display and enhancing memory usage monitoring.

### **Kevin Korukonda**

- Fixed flickering, lag, and freezing in the snake game by optimizing the rendering pipeline in bananaGPU.cpp, implementing frame rate control, and improving the placeFood function and collision detection logic.
- Collaborated with Varnit to resolve controller input issues in bananaController.cpp, ensuring all keys, including "X," worked correctly by handling SDL_KEYDOWN and SDL_KEYUP events.
- Added a toggleable Gaussian Blur effect in bananaGPU.cpp using a 5x5 kernel, integrated into the rendering pipeline, and activated with the "Q" key.

### **Pranav Purathepparambil**

- CPU & Memory (Check-In 1): Built out the core CPU instruction pipeline (R-type, I-type), managed the program counter and registers, and implemented memory read/write, stack pointer initialization, and file I/O for SLUG loading.
- Console & Logger: Established the initial BananaConsole class and designed a multi-level logging system for debugging, error tracking, and performance insights.
- GitHub Setup: Created the project repository structure, configured GitHub Actions for continuous integration, and streamlined team collaboration.
- Code Cleanup (Post–Check-In 2): Facilitated refactoring to enhance code consistency, maintainability, and overall project organization.

### **Varnit Balivada**

- Controller Implementation: Led the implementation of the controller functionality, resolving an issue with the 'A' button due to a signed/unsigned mismatch in the state representation.
- Performance Metrics Feature: Developed a feature to monitor and display FPS, CPU usage, and memory usage in real-time, providing insights into emulator performance.
- Code Cleanup: Conducted a thorough cleanup of the codebase to enhance readability and maintainability, ensuring no new bugs were introduced prior to submission.

---

## Individual Highlights

<!-- Each team member describes a significant contribution they are proud of.   -->

### **Prasanth Dendukuri**

1. **GPU Architecture and SDL Integration**  
I designed and implemented the complete GPU architecture for the Banana Console, which serves as the visual interface between the emulator and the user. The challenge was to create a system that could efficiently translate the console's internal memory representation into a visual display. I approached this by first establishing a solid foundation with SDL (Simple DirectMedia Layer), setting up the window and renderer.
2. **SLUG File Rendering and Memory Integration**  
   A significant challenge was ensuring that various SLUG files (input.slug, box.slug, snake.slug) could be properly loaded and displayed. I implemented the memory interface that communicates with the BananaMemory system through the VRAM base address (0x6100).
3. **Screen Recording Feature**  
   As an extra feature, I implemented screen recording that allows users to capture their gameplay sessions. This was technically challenging as it required integrating with external tools while maintaining the emulator's performance. I solved this by creating a pipe-based interface to FFmpeg, which handles the video encoding process.  
   The implementation in `bananaGPU.cpp` includes methods for starting, stopping, and managing the recording process. Each frame is captured at the native resolution, then scaled and encoded into a high-quality MP4 file at 30fps. I optimized the recording process to minimize performance impact during gameplay, ensuring that the recording feature doesn't interfere with the user experience. The recording can be toggled on and off through a build flag, giving users flexibility in capturing their sessions.



### **Jaskaran Singh**

1. **GPU Framework & CPU-GPU Integration**  
   I collaborated with Prasanth on developing the initial GPU framework, focusing on refining his original implementation. During this work, I identified and fixed a critical CPU program counter error that was causing synchronization issues between the CPU and GPU. The bug was particularly challenging because it manifested intermittently - sometimes the program would run correctly, other times it would fail. By tracing through the execution flow, I discovered that the program counter wasn't being properly incremented in certain edge cases, which affected how the GPU received and processed instructions. Fixing this issue required a careful refactoring of the counter management logic in the CPU class while ensuring it maintained proper communication with the GPU components.

2. **Controller Implementation Debugging**  
   When Kevin and Varnit implemented the controller functionality, we found that the 'A' button wasn't responding consistently in games. I debugged the issue by analyzing the event handling in the controller implementation and discovered a subtle state management problem. The key issue was that the controller state wasn't being read properly as the "A" value was a top bit that was being signed off. I modified the controller code to correctly handle this and ensure that each key state was individually tracked, and would work in unison when
   other keys were pressed.

3. **Image Loading for Check-In 2**  
   For our second milestone, we needed to properly display images from slug files. I identified and fixed several issues in the GPU implementation that prevented proper loading of VRAM data. The problem was in an instruction count limit that was meant to release strain on the GPU, which caused the image to not load on the entire SDL window. By implementing proper address translation and memory copying routines, I ensured that image data was correctly loaded into VRAM and displayed on screen. This involved careful debugging of memory access patterns because the instruction limit had not impacted any other .slug file functionalities up to that point

4. **Snake Game Optimization**  
   We found that the snake game would pause momentarily whenever the snake ate food, disrupting gameplay. Through careful debugging, I traced this to issues in how the CPU was handling certain R-type instructions and the ADDI function specifically. The game was using these instructions to update the snake's position and check for food collisions. I optimized the implementation of these instructions to prevent unnecessary pauses in execution, resulting in smooth gameplay even during food collection events.

5. **Input Logger Extra Feature**  
   I developed an input logging feature that creates a detailed record of all user inputs with precise timestamps. This feature is activated using the `--log-input [file_name.txt]` command-line flag when launching the emulator. Each input event is recorded with a timestamp in seconds, creating a chronological record of user interaction. This feature proved valuable for debugging gameplay issues and understanding user behavior patterns. Implementing this required careful integration with the existing event handling system and adding command-line argument parsing to the main application.

6. **Performance Metrics Enhancement**  
   Building on Varnit's performance tracker feature, I made significant improvements to both accuracy and usability. I fixed issues with the CPU percentage calculation, which was previously reporting inaccurate values under certain conditions. I also enhanced the memory usage monitoring to provide more detailed information about heap allocation and stack usage. These improvements made the performance metrics more reliable for optimizing games and understanding system behavior under various loads.


### **Kevin Korukonda**

1. **Fixing Flickering**  
   The flickering issue in the snake game was most noticeable when the snake moved across the upper half of the screen. To address this, I made changes in the bananaGPU.cpp file. The problem was caused by improper clearing and updating of the frame buffer during rendering. I ensured that the frame buffer was consistently cleared before rendering each frame by modifying the clear and render functions. A lot of the problems also came from adding too many debug statements. This caused it to freeze and lag a lot. Additionally, I optimized the rendering pipeline to avoid redundant rendering calls, which reduced unnecessary computations. These changes eliminated the flickering and ensured smooth rendering of the game.

2. **Fixing Lag**  
   The lag issue was caused by inconsistent frame timing, which resulted in uneven gameplay. To fix this, I implemented a frame rate control mechanism in the main game loop. Using std::chrono, I calculated the time taken for each frame and added a delay to maintain a consistent frame rate of 60 FPS. This change was made in the main game file. By ensuring that each frame took the same amount of time, I was able to eliminate lag and provide a smoother gameplay experience. Additionally, I optimized the snake update logic in bananaMemory.cpp to ensure that only necessary updates were processed during each frame, further reducing computational overhead.

3. **Fixing Freezing**  
   The freezing issue occurred when the snake ate food, and the game would stop responding. After debugging, I identified that the placeFood function in bananaGPU.cpp was entering an infinite loop when trying to place food in a valid position. To fix this, I added a retry limit to the function and ensured that it exited gracefully if a valid position could not be found. I also improved the collision detection logic in bananaMemory.cpp to prevent the snake from colliding with itself or the boundaries, which could also cause the game to freeze. These changes ensured that the game continued running smoothly after the snake ate food.

### **Pranav Purathepparambil**

**Detailed Account of My Contributions (One-Page Summary)**

1. **CPU Implementation**  
   I began by examining I-type and R-type instructions, establishing a central opcode-dispatch pattern that made maintenance straightforward. Debugging the `.slug` file’s loop function proved challenging and required multiple visits to office hours, but resolving this bug was essential for stable emulation. Careful handling of the program counter (PC), branching, and jump edge cases prevented infinite loops and off-by-one errors. Implementing setup/loop sequences further tied the CPU to the rest of the system and maintained a smooth 60 FPS cycle.

2. **Memory Management**  
   My work on `BananaMemory` allowed for consistent reads and writes across RAM, VRAM, and I/O regions. Functions like `l8u`, `l16`, and `l32` ensured proper big-endian alignment, while boundary checks prevented corruption. Rigorous testing of SLUG file loading and memory initialization gave the emulator a dependable start-up process prior to Check-In 1.

3. **Initial BananaConsole & Overall Architecture**  
   I jump-started the `BananaConsole` class to coordinate CPU, Memory, GPU, and Logger components within a unified run loop. By clearly defining how the CPU’s loop aligned with the GPU’s render calls and user event processing, we avoided conflicts and maintained a logical flow that resembled a realistic console operating system.

4. **Logger Design & Implementation**  
   Recognizing the need for precise debugging tools, I co-developed the `BananaLogger`. Adding multiple log levels (debug, info, warning, error) gave the team granular control over diagnostic output. This approach helped us pinpoint subtle timing or synchronization issues, especially during CPU-GPU interaction testing.

5. **GitHub Setup & Continuous Integration**  
   From the outset, I organized our repository structure to reflect a modular design, assigning distinct source and header files for each subsystem. I then introduced GitHub Actions to automate builds and tests on every commit, catching compile-time errors early and reinforcing consistent coding standards across branches.

6. **Cleanup After Check-In 2**  
   As new modules were integrated, minor inconsistencies and redundant logic crept in. I led a refactoring phase to rename variables, simplify overly complex functions, and clear out stale comments. This cleanup not only improved readability and maintainability but also safeguarded against unexpected side effects, making the codebase more accessible to team members.

### **Varnit Balivada**

1. **Controller Implementation**  
   I led the implementation of the controller functionality in the `BananaController` class. The initial challenge was to ensure that the controller could accurately capture and process multiple key presses simultaneously. During development, we encountered an issue where the 'A' button was not functioning as expected. After debugging, we discovered that the problem stemmed from a signed/unsigned issue in the state representation. I corrected this by ensuring that the `controllerState` was consistently treated as an unsigned value, allowing for proper bitwise operations. Debugging involved testing with various key combinations to ensure responsiveness and accuracy. The final solution provided an input handling mechanism that allowed players to control the game using the keyboard.

2. **Performance Metrics Feature**  
   I developed the performance metrics feature to monitor and display FPS, CPU usage, and memory usage in real-time within the `BananaConsole` class. I utilized the `getrusage` function to gather CPU and memory statistics and implemented a toggle mechanism using the 'f' key for user control. The metrics are calculated and printed to the console every second when enabled. The final implementation provided insights into the emulator's performance, which may help in optimization efforts for future games being played on the emulator.

3. **Code Cleanup Prior to Submission**  
   I helped clean up the codebase to improve readability and maintainability. This involved refactoring functions across various classes, including `BananaCPU` and `BananaGPU`, to ensure consistent naming conventions and remove redundant logic. The challenge was to make sure that the cleanup did not introduce new bugs or alter existing functionality.

### **Kevin Korukonda**

1. **Controller Input Fixes**  
   Varnit and I worked together to fix the controller input issues in bananaController.cpp. Initially, certain keys, especially the "X" key, were not being recognized by the game. After investigating, we found that the processEvent function was not correctly mapping SDL key codes to the corresponding controller states. To fix this, we updated the key mapping logic to ensure that all keys, including "X," were properly handled.

   Additionally, we noticed that the controller state was not being reset correctly when keys were released, which caused unpredictable behavior in the game. To address this, we modified the processEvent function to handle both SDL_KEYDOWN and SDL_KEYUP events. This ensured that the controller state accurately reflected the current state of the keys. After testing the changes extensively, we confirmed that all keys, including "X," worked as expected. This collaboration improved the responsiveness and reliability of the controller input.

2. **Gaussian Blur**
   To implement the Gaussian Blur feature, I made changes in bananaGPU.cpp and bananaGPU.h. The goal was to create a toggleable blur effect that could be activated by pressing the "Q" key. First, I added a blurEnabled boolean variable in bananaGPU.h to track whether the blur effect was active. I also implemented a toggleBlur function to toggle this variable and log the current state. This function was called in the processEvents method whenever the "Q" key was pressed.

3. **Gaussian Blur Algorithm**
   The Gaussian Blur algorithm was implemented in the applyGaussianBlur function in bananaGPU.cpp. I used a 5x5 Gaussian kernel to process the screen's pixel buffer. The algorithm applied the kernel to each pixel, calculating the weighted average of the surrounding pixels to create the blur effect. The processed pixels were stored in a temporary buffer and then copied back to the main pixel buffer. This ensured that the blur effect was applied dynamically during rendering.

---

## File Organization and Design Decisions

Our project’s file organization follows a structured format to ensure maintainability:  
final_project/\
|-- .github/\
|-- build/\
|-- docs/\
|-- games/\
|-- gpu/\
|-- hws/\
|-- SDL2.framework/\
|-- src/\
| |-- bananaConsole.cpp\
| |-- bananaConsole.h\
| |-- bananaController.cpp\
| |-- bananaController.h\
| |-- bananaCPU.cpp\
| |-- bananaCPU.h\
| |-- bananaGPU.cpp\
| |-- bananaGPU.h\
| |-- bananaLogger.cpp\
| |-- bananaLogger.h\
| |-- bananaMemory.cpp\
| |-- bananaMemory.h\
| |-- common.h\
| |-- main.cpp\
| |-- sdl_wrapper.h\
|-- tests/\
|-- .clang-format\
|-- .gitignore\
|-- bananaslug_documentation.pdf\
|-- CMakeLists.txt\
|-- LICENSE\
|-- Makefile\
|-- README.md\
|-- report.md\
|-- report.pdf\

**Directory Structure Explanation**

1. **Clear Separation of Concerns:** Placing all core source files in the `src/` directory ensures that anyone navigating the project immediately knows where to find the main C++ code. This separation also streamlines version control, compilation, and general maintenance.

2. **Logical Groupings:** Subfolders like `tests/`, `docs/`, and `games/` keep supporting components and documentation apart from production code. This prevents code clutter and makes it easier for contributors to understand each folder’s purpose at a glance.

3. **Framework & Dependencies Isolation:** The presence of `SDL2.framework` and the `hws/` folder signals that frameworks, libraries, or external dependencies are neatly contained, so future upgrades or changes won’t disrupt the core codebase.

4. **Build and Output Encapsulation:** The `build/` directory consolidates all generated objects, executables, and intermediate files, maintaining a clean separation between source files and build artifacts. This makes cleaning and rebuilding the project simpler and helps avoid accidental check-ins of binary files.

5. **Cross-Platform Friendly:** By centering project configuration in files like `CMakeLists.txt` and `Makefile` at the root level, the structure remains flexible for different tools and build systems. Integrating CI/CD pipelines (e.g., through `.github/`) is also more straightforward when top-level files clearly define the build process.

Overall, this organization optimizes clarity, collaboration, and scalability, making the project easier to navigate, contribute to, and maintain over time.

---

## Extra Features and Their Impact

### **Performance Metrics Feature**

- **Description of the feature**: The performance metrics feature was implemented to monitor and display key performance indicators such as Frames Per Second (FPS), CPU usage, and memory usage in real-time. This feature provides insights into the emulator's performance.

- **Modifications required to implement it**: To implement this feature, Varnit integrated the `getrusage` function to gather CPU and memory statistics, with Jaskaran later enhancing the accuracy of CPU percentage calculations and providing more detailed memory usage reporting. A toggle mechanism using the 'f' key was designed, allowing users to start and stop the display of performance metrics at will. The metrics are calculated and printed to the console every second when enabled. Debugging involved ensuring that the timing of the metrics was accurate and that the feature did not adversely affect the emulator's performance. The final implementation provided a clear and concise output of performance metrics, enhancing the overall user experience and aiding in future optimization efforts.

### **Input Logger Feature**

- **Description of the feature**: The input logging feature records all user inputs with precise timestamps, creating a chronological record of user interaction throughout a gaming session. This feature is enabled via an optional command-line flag `--log-input [file_name.txt]` when launching the emulator.

- **Modifications required to implement it**: Implementing this feature required extending the controller class to track and record input events, and creating a logging subsystem specifically for user inputs. Each controller input is captured along with a high-precision timestamp (in seconds), then written to the specified output file in real-time. The implementation had to be carefully designed to minimize performance impact while running, ensuring that the logging process didn't interfere with gameplay. This feature provides valuable debugging information for game developers and allows for the creation of automated playback or testing scenarios based on recorded input sequences.

- **Still a Work in Progress**: I plan on adding to this feature and eventually turning into a system where users can use their keystroke logs to run a simulated version of a game. An example of this would be running a keystroke file with the banana emulator, and it replays your keystrokes the same you did when you recorded them.

### **Extra Feature 2: Gaussian Blur Feature**

Description of the Feature:
The Gaussian Blur feature adds a visual effect to the game, making the screen appear blurry. This effect can be toggled on and off by pressing the "Q" key during gameplay. When enabled, the blur is applied dynamically to the screen, creating a smooth and visually appealing effect. Pressing "Q" again disables the blur, returning the screen to its original state.

Modifications Required to Implement It:
To implement the Gaussian Blur, changes were made in bananaGPU.cpp and bananaGPU.h. A blurEnabled boolean variable was added to track whether the blur effect is active. The toggleBlur function was implemented to toggle this variable when the "Q" key is pressed, and the processEvents method was updated to handle the "Q" key input. The applyGaussianBlur function was created to apply a 5x5 Gaussian kernel to the screen's pixel buffer, blurring the image. Finally, the render function was modified to call applyGaussianBlur if blurEnabled is true, integrating the blur effect into the rendering pipeline.

### **Extra Feature 3: Screen Recoding Gameplay**
**Technical implementation**: 
  - The recording functionality is implemented in the `BananaGPU` class with several key components:
    - A pipe-based interface to FFmpeg that handles video encoding
    - Frame capture system integrated with the rendering pipeline
    - Buffer management to minimize performance impact during recording
  - The implementation uses the `popen()` function to create a pipe to an FFmpeg process, which receives raw frame data and encodes it into an MP4 file
  - Each frame is captured at the native resolution (64x60 pixels), then scaled to the display size (640x600) while maintaining the original pixel art aesthetic
  - The video is encoded at 30 frames per second using the H.264 codec (libx264) with medium preset and high quality settings (CRF 18)
  - The pixel format is converted from BGRA (used by SDL) to YUV420p for optimal video compression

---

## Application of Course Topics

- **C++ Concepts Used:**

  - **Function Pointers & Maps:** The CPU dispatch mechanism relies on `std::unordered_map` of function pointers for decoding and executing both I-type and R-type instructions.
  - **Pointer Arithmetic & Memory Management:** Classes like `BananaMemory` handle direct reads, writes, and alignment checks, demonstrating lower-level pointer arithmetic within a higher-level class structure.
  - **Timing with `<chrono>`:** The console uses `std::chrono` and `std::this_thread::sleep_for()` to synchronize CPU execution with the GPU rendering loop, ensuring a stable 60 FPS.
  - **References & Pointers in OOP:** Components pass pointers (e.g., `BananaMemory*`, `BananaConsole*`) to share state safely, highlighting explicit memory ownership and object relationships.

- **GitHub Collaboration:**

  - **Continuous Integration:** A GitHub Actions workflow runs automatically on each commit and pull request, compiling the code and catching build issues early.
  - **Branching & Pull Requests:** Team members used separate branches for features (e.g., GPU, Controller, Memory) and merged changes via pull requests to maintain code quality.
  - **Issues & Project Boards:** Tracked tasks and bugs with GitHub Issues and Project Boards, facilitating smooth collaboration and allowing the team to plan sprints effectively.

- **Best Practices:**
  - **Modular Architecture:** Each major subsystem (CPU, Memory, GPU, Controller) is placed in dedicated files, improving readability and maintainability.
  - **Clean Code & Refactoring:** Regular cleanup (e.g., after Check-In 2) minimized redundant logic and ensured consistent naming conventions.
  - **Consistent Formatting:** A `.clang-format` file standardizes code style, making it easier for multiple contributors to work on the same files without merge conflicts or style drift.
  - **Robust Logging & Debugging:** Through the `BananaLogger` class, the project supports granular logging levels (debug, info, warning, error) to quickly diagnose issues without overwhelming the console output.

---

## Debugging and Issues Faced
### **Issue 1: Controller Input Not Registering Properly**

- **Problem Description**: The 'A' and 'X' buttons were not functioning correctly in games. The 'A' button would not register at all, while the 'X' button would work inconsistently.
  
- **Debugging Steps**:
  1. First, we added logging statements in the controller's processEvent function to trace which key codes were being received and how they were being mapped to controller states.
  2. We discovered that the state representation had a signed/unsigned issue when handling the 'A' button, as it was mapped to the top bit of the state value.
  3. For the 'X' button, we found that the key mapping logic wasn't correctly handling the SDL key code translation.
  4. We also identified that the controller state wasn't being properly reset when keys were released, causing inconsistent behavior.
  
- **Solution**: 
  1. Jaskaran modified the controller code to ensure that the controllerState was consistently treated as an unsigned value, allowing proper bitwise operations for the 'A' button.
  2. The team updated the key mapping logic to correctly handle all keys, including 'X'.
  3. We enhanced the processEvent function to properly handle both SDL_KEYDOWN and SDL_KEYUP events, ensuring accurate state management.

### **Issue 2: Snake Game Flickering and Freezing**

- **Problem Description**: The snake game displayed severe flickering, especially in the upper half of the screen, and would occasionally freeze completely when the snake ate food.
  
- **Debugging Steps**:
  1. Kevin added strategic logging to identify when and where the flickering occurred, discovering it was most pronounced during specific frame renders.
  2. Through code review, we found that the frame buffer wasn't being consistently cleared before rendering each frame.
  3. For the freezing issue, we added a timeout counter to determine where the code was getting stuck.
  4. We traced the freezing to the placeFood function in bananaGPU.cpp, which was entering an infinite loop when trying to find a valid position for new food.
  
- **Solution**:
  1. Optimized the rendering pipeline by ensuring the frame buffer was consistently cleared before rendering each frame.
  2. Reduced excessive debug statements that were causing lag and freezing.
  3. Added a retry limit to the placeFood function so it would exit gracefully if a valid position couldn't be found.
  4. Improved collision detection logic to prevent game-stopping conditions.

### **Issue 3: CPU Program Counter Synchronization with GPU**

- **Problem Description**: Intermittent failures occurred in the CPU-GPU synchronization, where sometimes the program would run correctly and other times it would fail completely.
  
- **Debugging Steps**:
  1. Jaskaran added extensive logging around the program counter incrementation to trace its behavior across different execution paths.
  2. We discovered that the program counter wasn't being properly incremented in certain edge cases, particularly during branching operations.
  3. This affected how the GPU received and processed instructions, causing unpredictable behavior.
  
- **Solution**:
  1. Refactored the counter management logic in the CPU class to handle all edge cases correctly.
  2. Ensured proper communication with GPU components by validating the instruction sequence.
  3. Added additional validation to prevent off-by-one errors in the program counter.

### **Issue 4: Image Loading from SLUG Files**

- **Problem Description**: Images weren't loading properly from SLUG files for Check-In 2, displaying either partially or not at all.
  
- **Debugging Steps**:
  1. We traced the memory mapping between the CPU's memory space and the GPU's VRAM to identify where the data transfer was failing.
  2. Jaskaran discovered that an instruction count limit, intended to reduce GPU strain, was preventing complete image loading.
  3. We analyzed the memory access patterns to determine why this affected image files but not other SLUG files.
  
- **Solution**:
  1. Implemented proper address translation to ensure correct memory mapping.
  2. Adjusted the instruction count limit to accommodate larger image files.
  3. Created better memory copying routines to ensure complete image data transfer to VRAM.

### **Issue 5: Snake Game Pausing When Eating Food**

- **Problem Description**: The snake game would momentarily pause whenever the snake ate food, disrupting the smooth gameplay experience.
  
- **Debugging Steps**:
  1. We added timing logs around the food collision detection and snake update logic.
  2. Jaskaran traced the issue to how the CPU was handling certain R-type instructions and the ADDI function.
  3. Through assembly code analysis, we determined exactly how these instructions were being used in the game's food collection logic.
  
- **Solution**:
  1. Optimized the implementation of R-type instructions and the ADDI function in the CPU.
  2. Streamlined the collision detection process to minimize processing overhead.
  3. These changes resulted in smooth, consistent gameplay even during food collection events.

---

## Screenshots and Demonstrations

<!-- ![Screenshot 1](path/to/screenshot1.png)
*Figure 1: [Description of Screenshot 1]*

![Screenshot 2](path/to/screenshot2.png)
*Figure 2: [Description of Screenshot 2]*   -->

---

## Reflection and Feedback

### **Things We Liked:**

- Creativity in Extra Features: One of the enjoyable aspects of the project was the freedom we had to implement extra features. This allowed us to get creative and enhance the emulator beyond its basic functionality. For instance, the addition of the performance metrics feature was a fun addition that also provided insights into the emulator's performance. In addition, the blur feature was also fun to implement and see it work although it has no real use. We like how the permission to add features enhanced the project's engagement even further.
- Team Collaboration and Individual Focus: Working as a team was another fun aspect. We effectively communicated and collaborated on various components, which let us improve on our individual and teamwork skills. Each team member was able to hone in on their specific section of the emulator, allowing us to focusa on and refine our respective tasks. It was exciting to see everything connect and work seamlessly after merging our contributions and testing the finished project. This made the final product feel like a true team achievement.


### **Things We Disliked:**

- Debugging Challenges: One of the more frustrating aspects of the project was the debugging process, particularly when it came to resolving issues related to the controller input. We encountered several challenging bugs like the "A" button not working as intended. This took a long time to fix but we finally figured out it was a signed/unsigned issue and made changes accordingly to let this one button work.
-- Time Management: Another challenge we faced was managing our time effectively throughout the project. With multiple components to develop and integrate, it was easy to underestimate the time required for debugging and testing. This sometimes led to last-minute rushes to meet the check-ins, which added unnecessary stress. This was also because we had other projects from other classes, which made it even harder to manage our own time. Another reason for this is the time conflcit between our schedules, so the weekly mandatory section was really helpful.


### **How This Project Reinforced Course Topics**

**Taking Input from a File:** In CSE111, we learned the fundamentals of file I/O—reading data in various formats and storing it appropriately. The Banana Console expanded on this by reading the SLUG file into memory, validating its size, and carefully mapping sections (like ROM data) to the correct addresses.
**Organizing the Array into Stack Space:** The course introduced stack memory concepts—most notably the need for structured allocation and pointer management. Here, we used a defined stack pointer (initialized at 0x6100) to store and retrieve data in an organized manner, mirroring the real-world process of function calls and returns.
**Organizing Modules into Separate Classes:** A recurring theme in class was the importance of modular design. Splitting the CPU, Memory, GPU, and Controller logic into distinct classes made the code more maintainable and allowed each component to be developed, tested, and debugged in isolation.
**CI/CD Pipeline:** Throughout CSE111, we emphasized testing early and often. Implementing a GitHub Actions pipeline provided automated compilation and testing on each commit, catching errors before they could propagate. This real-world application of a CI/CD workflow reinforced the value of continuous integration in software projects.

---

## Conclusion

Overall, the Banana Console project offered a practical, hands-on way to apply what we learned in CSE111—encompassing everything from file I/O and memory organization to modular software design and CI/CD pipelines. Our team’s focused approach to building core components (CPU, Memory, GPU, Controller) and carefully orchestrating them in the BananaConsole laid a solid groundwork for the emulator. This synergy not only validated our classroom knowledge but also fostered a deeper understanding of real-world systems programming challenges.

Looking ahead, there are exciting paths for expansion. We could refine performance through more sophisticated scheduling or caching strategies, add support for complex graphics operations, or explore advanced debugging features in the Logger. These enhancements would further improve both the emulator’s stability and our insight into systems-level development.

---

## References

- [Library/Framework 1]
- [Documentation/Article]
