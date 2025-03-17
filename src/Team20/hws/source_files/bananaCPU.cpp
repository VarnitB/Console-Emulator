#include "bananaCPU.h"
#include "bananaConsole.h"
#include "bananaController.h"
#include "bananaMemory.h"
#include "bananaGPU.h"
#include <chrono>
#include <thread>
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

#include <functional>
#include <unordered_map>

#include "common.h"

BananaCPU::BananaCPU(BananaConsole* console) : console(console), pc(0x8000) {
  // Initialize registers to zero (now as signed integers)
  for (int i = 0; i < NUM_REGISTERS; i++) {
    registers[i] = 0;
  }

  // I-type instructions
  iTypeOpTable.insert(std::make_pair(0x00, &BananaCPU::S8));   // Store 8-bit
  iTypeOpTable.insert(std::make_pair(0x13, &BananaCPU::JAL));  // Jump and Link
  iTypeOpTable.insert(std::make_pair(0x24, &BananaCPU::L16));  // Load 16-bit
  iTypeOpTable.insert(
      std::make_pair(0x25, &BananaCPU::BEQ));  // Branch if Equal
  iTypeOpTable.insert(std::make_pair(0x33, &BananaCPU::ADDI));  // Add Immediate
  iTypeOpTable.insert(
      std::make_pair(0x34, &BananaCPU::L8U));  // Load 8-bit Unsigned
  iTypeOpTable.insert(
      std::make_pair(0x3A, &BananaCPU::BNE));  // Branch if Not Equal
  iTypeOpTable.insert(std::make_pair(0x3B, &BananaCPU::J));    // Jump
  iTypeOpTable.insert(std::make_pair(0x3D, &BananaCPU::S16));  // Store 16-bit

  // R-type instructions
  rTypeOpTable.insert(std::make_pair(0x00, &BananaCPU::XOR));  // Exclusive Or
  rTypeOpTable.insert(std::make_pair(0x03, &BananaCPU::NOR));  // Nor
  rTypeOpTable.insert(std::make_pair(0x13, &BananaCPU::JR));   // Jump Register
  rTypeOpTable.insert(
      std::make_pair(0x1F, &BananaCPU::SRL));  // Shift Right Logical
  rTypeOpTable.insert(
      std::make_pair(0x24, &BananaCPU::SLL));  // Shift Left Logical
  rTypeOpTable.insert(std::make_pair(0x26, &BananaCPU::ADD));  // Add
  rTypeOpTable.insert(std::make_pair(0x29, &BananaCPU::SUB));  // Subtract
  rTypeOpTable.insert(std::make_pair(0x31, &BananaCPU::SLT));  // Set Less Than
  rTypeOpTable.insert(std::make_pair(0x3C, &BananaCPU::OR));   // Or
  rTypeOpTable.insert(
      std::make_pair(0x3E, &BananaCPU::SRA));  // Shift Right Arithmetic
  rTypeOpTable.insert(std::make_pair(0x3F, &BananaCPU::AND));  // And
}

void BananaCPU::reset() {
  std::cout << "Resetting CPU..." << std::endl;

  // Initialize registers (now as signed integers)
  for (int i = 0; i < NUM_REGISTERS; i++) {
    registers[i] = 0;
  }

  // Set stack pointer (now as signed integer)
  registers[CPU_REG_STACK_POINTER] =
      static_cast<int32_t>(STACK_POINTER_START_ADDR);

  // Set program counter to start address
  pc = PC_START_ADDR;
  std::cout << "PC initialized to: 0x" << std::hex << pc << std::dec
            << std::endl;

  try {
    // Copy program data to RAM
    console->useMemory().copyDataToRAM();
    std::cout << "Program data copied to RAM" << std::endl;

    // Call setup
    setup();
    std::cout << "Setup completed" << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "Error in reset: " << e.what() << std::endl;
    throw;
  }
}

void BananaCPU::setup() {
  try {
    std::cout << "Starting setup..." << std::endl;
    uint32_t setup_address = console->useMemory().l32(SETUP_POINTER_ADDR);
    std::cout << "Setup address: 0x" << std::hex << setup_address << std::dec
              << std::endl;

    // Jump to setup function
    pc = setup_address;  // Directly set PC to setup address

    // Execute setup instructions until we hit a JR instruction
    while (true) {
      uint32_t instruction = console->useMemory().l32(pc);
      if (instruction == 0) {  // Skip NOPs
        pc += 4;
        continue;
      }

      uint32_t opcode = (instruction >> 26) & 0x3F;
      if (opcode == RTYPE_OPCODE) {
        uint32_t function = instruction & 0x3F;
        if (function == rTypeFunc::JR) {  // Stop at JR instruction
          break;
        }
      }

      step();
    }

    // Reset PC to program start
    pc = PC_START_ADDR;
    std::cout << "Setup complete, PC reset to: 0x" << std::hex << pc << std::dec
              << std::endl;
  } catch (const std::exception& e) {
    std::cerr << "Error in setup: " << e.what() << std::endl;
    throw;
  }
}

void BananaCPU::loop() {
  try {
    uint32_t loop_address = console->useMemory().l32(LOOP_POINTER_ADDR);
    pc = loop_address;

    // Track time for frame rate control
    auto lastFrameTime = std::chrono::high_resolution_clock::now();
    const auto frameDelay = std::chrono::milliseconds(16);  // ~60 FPS

    while (pc >= PC_START_ADDR && pc <= 0xFFFF) {
      // Process events first
      if (!processEvents()) {
        std::cout << "Quit event received" << std::endl;
        exit(0);
      }

      // Execute multiple instructions per frame
      for (int i = 0; i < 1000 && pc >= PC_START_ADDR && pc <= 0xFFFF; i++) {
        uint32_t instruction = console->useMemory().l32(pc);
        if (instruction == 0) {
          pc += 4;
          continue;
        }
        step();
      }

      // Check if it's time for a new frame
      auto currentTime = std::chrono::high_resolution_clock::now();
      if (currentTime - lastFrameTime >= frameDelay) {
        // Update and render GPU
        console->useGPU().updateFrameBuffer();
        console->useGPU().render();

        lastFrameTime = currentTime;
      } else {
        // Small sleep to prevent CPU overload
        std::this_thread::sleep_for(std::chrono::microseconds(100));
      }
    }
  } catch (const std::exception& e) {
    std::cerr << "Error in loop: " << e.what() << std::endl;
    throw;
  }
}

void BananaCPU::step() {
  // Remove debug output for better performance
  if (pc < PC_START_ADDR) {
    std::cerr << "PC GOT OUT OF RANGE (LESS THAN 0x8000)" << std::endl;
    return;
  }

  try {
    if (pc > 0xFFFF) {
      std::cerr << "PC out of memory bounds: 0x" << std::hex << pc << std::dec
                << std::endl;
      return;
    }

    uint32_t instruction = console->useMemory().l32(pc);
    uint32_t old_pc = pc;
    executeInstruction(instruction);

    if (pc == old_pc) {
      pc += 4;
    }
  } catch (const std::exception& e) {
    std::cerr << "Error in step() at PC 0x" << std::hex << pc << ": "
              << e.what() << std::dec << std::endl;
    throw;
  }
}

void BananaCPU::executeInstruction(uint32_t instruction) {
  uint32_t opcode = (instruction >> 26) & 0x3F;

  if (opcode == RTYPE_OPCODE) {
    execRType(instruction);
  } else {
    execIType(instruction);
  }
}

// RTYPE

void BananaCPU::execRType(uint32_t instruction) {
  uint32_t opcode = (instruction >> 26) & 0x3F;  // Bits 31-26
  uint32_t reg_a = (instruction >> 21) & 0x1F;   // Bits 25-21
  uint32_t reg_b = (instruction >> 16) & 0x1F;   // Bits 20-16
  uint32_t reg_c = (instruction >> 11) & 0x1F;   // Bits 15-11
  uint32_t shift = (instruction >> 6) & 0x1F;    // Bits 10-6
  uint32_t function = instruction & 0x3F;

  // std::cout << "Opcode: " << std::dec << static_cast<int>(opcode) << "\n";
  // std::cout << "Reg A: " << std::dec << static_cast<int>(reg_a) << "\n";
  // std::cout << "Reg B: " << std::dec << static_cast<int>(reg_b) << "\n";
  // std::cout << "Reg C: " << std::dec << static_cast<int>(reg_c) << "\n";
  // std::cout << "Shift: " << std::dec << static_cast<int>(shift) << "\n";
  // std::cout << "Function: " << std::dec << static_cast<int>(function) <<
  // "\n";

  auto it = rTypeOpTable.find(function);
  if (it != rTypeOpTable.end()) {
    // Call the corresponding function
    (this->*(it->second))(reg_a, reg_b, reg_c, shift);
  } else {
    std::cerr << "Unknown R-type function: " << function << std::endl;
  }
}

void BananaCPU::execIType(uint32_t instruction) {
  uint8_t reg_a = (instruction >> 21) & 0x1F;  // Bits 25-21
  uint8_t reg_b = (instruction >> 16) & 0x1F;  // Bits 20-16
  uint16_t immediate = instruction & 0xFFFF;   // Bits 15-0
  uint8_t op = (instruction >> 26) & 0x3F;     // Bits 31-26

  // std::cout << "I-Type instruction - Op: 0x" << std::hex <<
  // static_cast<int>(op)
  //         << " RegA: " << static_cast<int>(reg_a)
  //       << " RegB: " << static_cast<int>(reg_b)
  //     << " Imm: 0x" << immediate << std::dec << std::endl;

  // Find the function in the table
  auto it = iTypeOpTable.find(op);
  if (it != iTypeOpTable.end()) {
    // Call the function
    (this->*(it->second))(reg_a, reg_b, immediate);
  } else {
    std::cerr << "Unimplemented I-type opcode: 0x" << std::hex
              << static_cast<int>(op) << std::dec << std::endl;
    // Don't throw, just skip unimplemented instructions
    pc += 4;
  }
}

// I-type instructions

void BananaCPU::S8(uint32_t reg_a, uint32_t reg_b, uint32_t immediate) {
  uint32_t address = registers[reg_a] + immediate;
  if (address >= MEMORY_SIZE) {
    std::cerr << "Invalid S8 address: 0x" << std::hex << address << std::dec << std::endl;
    return;
  }
  // Rest of S8 code...
}
void BananaCPU::JAL(uint32_t reg_a, uint32_t reg_b, uint32_t immediate) {
  registers[31] = pc + 4;
  pc = (pc & 0xF0000000) | (immediate << 2); // MIPS-style address calculation
}
void BananaCPU::L16(uint32_t reg_a, uint32_t reg_b, uint32_t immediate) {
  uint32_t address = registers[reg_a] + immediate;
  registers[reg_b] = console->useMemory().l16(address);
  // std::cout << "[L16] Loaded value " << std::hex << "0x" << registers[reg_b]
  // << " from memory address " << std::hex << "0x" <<  address << " into R" <<
  // reg_b << std::endl;
}
void BananaCPU::BEQ(uint32_t reg_a, uint32_t reg_b, uint32_t immediate) {
  // std::cout << "[BEQ] Checking if R" << reg_a << " (" << registers[reg_a] <<
  // ") == R" << reg_b << " (" << registers[reg_b] << ")" << std::endl;
  if (registers[reg_a] == registers[reg_b]) {
    pc += 4 + (4 * immediate);
    // std::cout << "[BEQ] Branch taken, jumping to " << std::hex << "0x" <<  pc
    // << std::endl;
  } else {
    // std::cout << "[BEQ] Branch not taken" << std::endl;
  }
}
void BananaCPU::ADDI(uint32_t reg_a, uint32_t reg_b, uint32_t immediate) {
  registers[reg_b] = registers[reg_a] + static_cast<uint16_t>(immediate);
  // std::cout << "[ADDI] R" << reg_b << " = R" << reg_a << " (" <<
  // registers[reg_a] << ") + " << static_cast<int16_t>(immediate) << " -> " <<
  // registers[reg_b] << std::endl;
}
// Modified L8U method in bananaCPU.cpp to improve controller input handling
void BananaCPU::L8U(uint32_t reg_a, uint32_t reg_b, uint32_t immediate) {
  try {
    uint32_t address = registers[reg_a] + immediate;

    // Special case: Reading controller state from 0x7000
    if (address == CONTROLLER_IN_ADDR) {
      uint8_t controller_state = getControllerState();
      
      // Debug output to verify controller state being read by the game
      std::cout << "Game reading controller state: 0x" << std::hex 
                << static_cast<int>(controller_state) << std::dec << std::endl;
      
      // Store the value in the register without sign extension
      // This ensures the controller state is read as an unsigned value
      registers[reg_b] = static_cast<uint32_t>(controller_state);
      return;
    }

    uint8_t value = console->useMemory().l8u(address);
    registers[reg_b] = static_cast<uint32_t>(value);
  } catch (const std::exception &e) {
    std::cerr << "Error in L8U: " << e.what() << std::endl;
  }
}
void BananaCPU::BNE(uint32_t reg_a, uint32_t reg_b, uint32_t immediate) {
  // std::cout << "[BNE] Checking if R" << reg_a << " (" << registers[reg_a] <<
  // ") != R" << reg_b << " (" << registers[reg_b] << ")" << std::endl;
  if (registers[reg_a] != registers[reg_b]) {
    pc += 4 + (4 * immediate);
    // std::cout << "[BNE] Branch taken, jumping to " << std::hex << "0x" <<  pc
    // << std::endl;
  } else {
    // std::cout << "[BNE] Branch not taken" << std::endl;
  }
}
void BananaCPU::J(uint32_t reg_a, uint32_t reg_b, uint32_t immediate) {
  (void)reg_a;  // Unused parameter
  (void)reg_b;  // Unused parameter

  // Jump to the target address
  pc = (pc & 0xF0000000) | (immediate << 2);
  pc -= 4;  // Compensate for the pc += 4 in step()
}
void BananaCPU::S16(uint32_t reg_a, uint32_t reg_b, uint32_t immediate) {
  uint32_t address = registers[reg_a] + immediate;
  console->useMemory().write16(address, registers[reg_b]);
  // std::cout << "[S16] Storing " << std::hex << "0x" << registers[reg_b] << "
  // at memory address " << std::hex << "0x" <<  address << std::endl; std::cout
  // << "[DEBUG] Memory[" << address << "] updated to: " <<
  // console->useMemory().l16(address) << std::endl;
}

// R-type instructions

// 2.2.1 XOR: R[reg_c] = R[reg_a] ^ R[reg_b]
void BananaCPU::XOR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                    uint32_t shift) {
  registers[reg_c] = registers[reg_a] ^ registers[reg_b];
  // std::cout << "[XOR] R" << reg_c << " = R" << reg_a << " (" <<
  // registers[reg_a] << ") ^ R" << reg_b << " (" << registers[reg_b] << ") -> "
  // << registers[reg_c] << std::endl;
}

// 2.2.2 NOR: R[reg_c] = ~(R[reg_a] | R[reg_b])
void BananaCPU::NOR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                    uint32_t shift) {
  registers[reg_c] = ~(registers[reg_a] | registers[reg_b]);
  // std::cout << "[NOR] R" << reg_c << " = ~(R" << reg_a << " | R" << reg_b <<
  // ") -> " << registers[reg_c] << std::endl;
}

// 2.2.3 JR: PC = R[reg_a]
void BananaCPU::JR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                   uint32_t shift) {
  // std::cout << "[JR] Jumping to address in R" << std::dec << reg_a << " -> "
  // << std::hex << "0x" <<  registers[reg_a] << std::endl;
  pc = registers[reg_a];
}

// 2.2.4 SRL: R[reg_c] = (unsigned) R[reg_b] >> shift_value
void BananaCPU::SRL(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                    uint32_t shift) {
  registers[reg_c] = static_cast<uint32_t>(registers[reg_b]) >> shift;
  // std::cout << "[SRL] R" << reg_c << " = R" << reg_b << " >> " << shift <<
  // " -> " << registers[reg_c] << std::endl;
}

// 2.2.5 SLL: R[reg_c] = R[reg_b] << shift_value
void BananaCPU::SLL(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                    uint32_t shift) {
  registers[reg_c] = registers[reg_b] << shift;
  // std::cout << "[SLL] R" << reg_c << " = R" << reg_b << " << " << shift << "
  // -> " << registers[reg_c] << std::endl;
}

// 2.2.6 ADD: R[reg_c] = R[reg_a] + R[reg_b]
void BananaCPU::ADD(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                    uint32_t shift) {
  registers[reg_c] = registers[reg_a] + registers[reg_b];
  // std::cout << "[ADD] R" << reg_c << " = R" << reg_a << " + R" << reg_b << "
  // -> " << registers[reg_c] << std::endl;
}

// 2.2.7 SUB: R[reg_c] = R[reg_a] - R[reg_b]
void BananaCPU::SUB(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                    uint32_t shift) {
  registers[reg_c] = registers[reg_a] - registers[reg_b];
  // std::cout << "[SUB] R" << reg_c << " = R" << reg_a << " - R" << reg_b << "
  // -> " << registers[reg_c] << std::endl;
}

// 2.2.8 SLT: R[reg_c] = (R[reg_a] < R[reg_b])
void BananaCPU::SLT(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                    uint32_t shift) {
  registers[reg_c] = (registers[reg_a] < registers[reg_b]) ? 1 : 0;
}

// 2.2.9 OR: R[reg_c] = R[reg_a] | R[reg_b]
void BananaCPU::OR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                   uint32_t shift) {
  uint32_t result = registers[reg_a] | registers[reg_b];
  // std::cout << "[OR] R" << reg_c << " = R" << reg_a << " (" << std::hex <<
  // "0x" <<  registers[reg_a]
  //   << ") | R" << reg_b << " (" << std::hex << "0x" <<  registers[reg_b]
  //   << ") -> " << std::hex << "0x" <<  result << std::endl;
  registers[reg_c] = result;
}

// 2.2.10 SRA: R[reg_c] = (signed) R[reg_b] >> shift_value
void BananaCPU::SRA(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                    uint32_t shift) {
  int32_t signed_value = static_cast<int32_t>(registers[reg_b]);
  int32_t result = signed_value >> shift;
  // std::cout << "[SRA] R" << reg_c << " = R" << reg_b << " (" << std::hex <<
  // "0x" <<  signed_value
  //   << ") >> " << shift << " -> " << std::hex << "0x" <<  result <<
  //   std::endl;
  registers[reg_c] = result;
}

// 2.2.11 AND: R[reg_c] = R[reg_a] & R[reg_b]
void BananaCPU::AND(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c,
                    uint32_t shift) {
  uint32_t result = registers[reg_a] & registers[reg_b];
  // std::cout << "[AND] R" << reg_c << " = R" << reg_a << " (" << std::hex <<
  // "0x" <<  registers[reg_a]
  //           << ") & R" << reg_b << " (" << std::hex << "0x" <<
  //           registers[reg_b]
  //           << ") -> " << std::hex << "0x" <<  result << std::endl;
  registers[reg_c] = result;
}

uint8_t BananaCPU::getControllerState() const { return controller.getState(); }

bool BananaCPU::processEvents() {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    if (event.type == SDL_QUIT) {
      return false;  // Signal to quit
    }
    controller.processEvent(event);
  }
  return true;
}

// Snake segment structure
struct Segment {
    int x, y;
};

// Snake structure
struct Snake {
    std::vector<Segment> body;
    int direction; // 0: UP, 1: RIGHT, 2: DOWN, 3: LEFT
};

// Food structure
struct Food {
    int x, y;
};

// Game area dimensions
const int GAME_WIDTH = 640;
const int GAME_HEIGHT = 480;
const int SEGMENT_SIZE = 10;

// Initialize food at a random position
bool placeFood(Food &food, const Snake &snake) {
    const int maxRetries = 100; // Limit retries to avoid infinite loop
    for (int attempt = 0; attempt < maxRetries; ++attempt) {
        food.x = (std::rand() % (GAME_WIDTH / SEGMENT_SIZE)) * SEGMENT_SIZE;
        food.y = (std::rand() % (GAME_HEIGHT / SEGMENT_SIZE)) * SEGMENT_SIZE;

        // Ensure food does not overlap with the snake
        bool validPosition = true;
        for (const auto &segment : snake.body) {
            if (segment.x == food.x && segment.y == food.y) {
                validPosition = false;
                break;
            }
        }

        if (validPosition) {
            return true; // Successfully placed food
        }
    }

    std::cerr << "Failed to place food after " << maxRetries << " attempts!" << std::endl;
    return false; // Failed to place food
}

// Update the snake's position and handle growth
bool updateSnake(Snake &snake, const Food &food, bool &foodEaten) {
    // Calculate new head position
    Segment newHead = snake.body.front();
    switch (snake.direction) {
        case 0: newHead.y -= SEGMENT_SIZE; break; // UP
        case 1: newHead.x += SEGMENT_SIZE; break; // RIGHT
        case 2: newHead.y += SEGMENT_SIZE; break; // DOWN
        case 3: newHead.x -= SEGMENT_SIZE; break; // LEFT
    }

    // Check for collisions with boundaries
    if (newHead.x < 0 || newHead.x >= GAME_WIDTH || newHead.y < 0 || newHead.y >= GAME_HEIGHT) {
        return false; // Game over
    }

    // Check for collisions with the snake's body
    for (const auto &segment : snake.body) {
        if (newHead.x == segment.x && newHead.y == segment.y) {
            return false; // Game over
        }
    }

    // Add new head to the snake
    snake.body.insert(snake.body.begin(), newHead);

    // Check if food is eaten
    if (newHead.x == food.x && newHead.y == food.y) {
        foodEaten = true;
    } else {
        // Remove the tail if no food is eaten
        snake.body.pop_back();
    }

    return true; // Continue game
}

// Render the snake
void renderSnake(BananaGPU &gpu, const Snake &snake) {
    for (const auto &segment : snake.body) {
        gpu.renderBox(segment.x, segment.y, SEGMENT_SIZE, SEGMENT_SIZE);
    }
}

// Render the food
void renderFood(BananaGPU &gpu, const Food &food) {
    gpu.renderBox(food.x, food.y, SEGMENT_SIZE, SEGMENT_SIZE);
}

int main() {
    std::srand(std::time(nullptr)); // Seed random number generator

    BananaConsole console("path/to/rom");
    console.useCPU().reset();

    Snake snake = {{{100, 100}, {90, 100}, {80, 100}}, 1}; // Initial snake
    Food food;
    if (!placeFood(food, snake)) {
        std::cerr << "Failed to initialize food!" << std::endl;
        return 1; // Exit if food cannot be placed
    }

    const std::chrono::microseconds frameTime(16667); // ~16.667 ms per frame
    bool running = true;

    while (running) {
        auto frameStart = std::chrono::high_resolution_clock::now();

        // Process events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            console.useController().processEvent(event);
        }

        // Update snake direction based on controller input
        uint8_t controllerState = console.useController().getState();
        if (controllerState & 0x10 && snake.direction != 2) snake.direction = 0; // UP
        if (controllerState & 0x20 && snake.direction != 0) snake.direction = 2; // DOWN
        if (controllerState & 0x40 && snake.direction != 1) snake.direction = 3; // LEFT
        if (controllerState & 0x80 && snake.direction != 3) snake.direction = 1; // RIGHT

        // Update snake
        bool foodEaten = false;
        if (!updateSnake(snake, food, foodEaten)) {
            std::cout << "Game Over!" << std::endl;
            break; // Exit game loop
        }

        // Place new food if eaten
        if (foodEaten) {
            if (!placeFood(food, snake)) {
                std::cerr << "Failed to place new food!" << std::endl;
                break; // Exit game loop
            }
        }

        // Render frame
        console.useGPU().clear();
        renderSnake(console.useGPU(), snake);
        renderFood(console.useGPU(), food);
        console.useGPU().render();

        // Maintain frame rate
        auto frameEnd = std::chrono::high_resolution_clock::now();
        auto frameDuration = std::chrono::duration_cast<std::chrono::microseconds>(frameEnd - frameStart);
        if (frameDuration < frameTime) {
            std::this_thread::sleep_for(frameTime - frameDuration);
        }
    }

    return 0;
}