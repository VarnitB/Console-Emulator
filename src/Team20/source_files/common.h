#pragma once

// CPU Register Definitions
#define CPU_REG_ZERO 0                  // Zero Register - Always returns zero
#define CPU_REG_STACK_POINTER 29        // Stack Pointer Register
#define CPU_REG_PROGRAM_COUNTER 0xFFFC  // Start Address for Program Counter
#define CPU_PC_MAX 0xFFFF

// Program Counter Constraints
#define CPU_PROGRAM_COUNTER_MIN 0x8000
#define MEM_ARRAY_SIZE 0x10000

#define CONTROLLER_A_MASK ((uint8_t)0x80)
#define CONTROLLER_B_MASK ((uint8_t)0x40)
#define CONTROLLER_SELECT_MASK ((uint8_t)0x20)
#define CONTROLLER_START_MASK ((uint8_t)0x10)
#define CONTROLLER_UP_MASK ((uint8_t)0x08)
#define CONTROLLER_DOWN_MASK ((uint8_t)0x04)
#define CONTROLLER_LEFT_MASK ((uint8_t)0x02)
#define CONTROLLER_RIGHT_MASK ((uint8_t)0x01)

#define NUM_REGISTERS 32
#define PC_START_ADDR 0x8000
#define STACK_POINTER_START_ADDR 0x6100
#define SETUP_POINTER_ADDR 0x81E0
#define LOOP_POINTER_ADDR 0x81E4
#define RTYPE_OPCODE 38

#define RAM_ADDR 0x7000
#define MAX_RAM_SIZE 0x7000
#define BANANA_MEM_FILESIZE 0x8000
#define ROM_DATA_ADDR 0x81e8
#define RAM_DATA_ADDR 0x81ec
#define DATA_SIZE_ADDR 0x81f0
#define CONTROLLER_IN_ADDR 0x7000
#define STDIN_ADDR 0x7100
#define STDOUT_ADDR 0x7110
#define STDERR_ADDR 0x7120
#define STOP_ADDR 0x7200

enum iTypeOpcode {
  S8 = 0,
  JAL = 19,
  L16 = 36,
  BEQ = 37,
  ADDI = 51,
  L8U = 52,
  BNE = 58,
  J = 59,
  S16 = 61
};

enum rTypeFunc {
  XOR = 0,
  NOR = 3,
  JR = 19,
  SRL = 31,
  SLL = 36,
  ADD = 38,
  SUB = 41,
  SLT = 49,
  OR = 60,
  SRA = 62,
  AND = 63
};

#define FRAME_DELAY_MS 16
#define SMALL_SLEEP_TIME 100
#define INSTR_LIMIT 1000
#define FRAME_TIME_MICRO_S 16667


#define DISPLAY_WIDTH 64
#define DISPLAY_HEIGHT 60
#define DISPLAY_SCALE 10