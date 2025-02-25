#pragma once

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

#include "common.h"
#include "bananaController.h"

// Forward declarations
class BananaConsole;
class BananaGPU;

class BananaCPU {
 private:
  BananaConsole* console;
  BananaController controller;
  uint16_t pc;
  uint16_t registers[NUM_REGISTERS];

  void executeInstruction(uint32_t instruction);
  void execIType(uint32_t instruction);
  void execRType(uint32_t instruction);

  // I type
  void S8(uint32_t reg_a, uint32_t reg_b, uint32_t immediate);
  void JAL(uint32_t reg_a, uint32_t reg_b, uint32_t immediate);
  void L16(uint32_t reg_a, uint32_t reg_b, uint32_t immediate);
  void BEQ(uint32_t reg_a, uint32_t reg_b, uint32_t immediate);
  void ADDI(uint32_t reg_a, uint32_t reg_b, uint32_t immediate);
  void L8U(uint32_t reg_a, uint32_t reg_b, uint32_t immediate);
  void BNE(uint32_t reg_a, uint32_t reg_b, uint32_t immediate);
  void J(uint32_t reg_a, uint32_t reg_b, uint32_t immediate);
  void S16(uint32_t reg_a, uint32_t reg_b, uint32_t immediate);

  // R type
  void XOR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void NOR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void JR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void SRL(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void SLL(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void ADD(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void SUB(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void SLT(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void OR(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void SRA(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);
  void AND(uint32_t reg_a, uint32_t reg_b, uint32_t reg_c, uint32_t shift);

  // Store the opcode function table inside the class
  // opcode mapping for i type
  std::unordered_map<uint8_t, void (BananaCPU::*)(uint32_t, uint32_t, uint32_t)>
      iTypeOpTable;

  // function code mapping for r type
  std::unordered_map<uint8_t, void (BananaCPU::*)(uint32_t, uint32_t, uint32_t,
                                                  uint32_t)>
      rTypeOpTable;

 public:
  BananaCPU(BananaConsole* console);

  void setup();
  void loop();

  void reset();
  void step();  // Execute one instruction
  
  // Get the current controller state
  uint8_t getControllerState() const;
  
  // Process SDL events and update controller
  bool processEvents();
};