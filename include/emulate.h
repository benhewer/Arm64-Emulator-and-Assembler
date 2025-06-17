#ifndef EMULATE_H
#define EMULATE_H

#include "defs.h"

#define NUM_GEN_REGISTERS 32
#define MEM_SIZE 2 << 20
#define U8_BITS 8

#define TERMINATE_INSTR 0x8a000000

typedef union {
  i32 w; // lower 32 bit of reg
  i64 x; // all 64 bits of reg
} Register;

typedef struct {
  u8 neg_cond : 1;
  u8 zero_cond : 1;
  u8 carry_cond : 1;
  u8 overflow_cond : 1;
} PSTATE_Reg;

typedef struct {
  Register registers[NUM_GEN_REGISTERS];
  int program_counter;
  PSTATE_Reg pstate;
  u8 memory[MEM_SIZE];
} Program_State;

#endif
