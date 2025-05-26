#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_types.h"

#define NUM_GEN_REGISTERS 31
#define MEM_SIZE 2 << 20
#define U8_BITS 8

typedef union {
  i32 w; // lower 32 bit of reg
  i64 x; // all 64 bits of reg  
} Register;

struct PSTATE_Reg {
  u8 neg_cond : 1;
  u8 zero_cond : 1;
  u8 carry_cond : 1;
  u8 overflow_cond : 1;
};

struct Program_State {
  Register registers[NUM_GEN_REGISTERS];
  u64 program_counter;
  struct PSTATE_Reg pstate;
  u8 memory[MEM_SIZE];
};

void printerr(char *err_msg) {
  fprintf(stderr, "./emulate: %s\n", err_msg);
}

u32 fetch_word(struct Program_State *prg, int addr) {
  u32 fetched = 0;

  for (int i = 0; i < 4; i++) {
    fetched |= prg->memory[addr + i] << (U8_BITS * i);
  }

  return fetched;
}

void printState(struct Program_State *program_state, FILE *output_stream) {
  fprintf(output_stream, "Registers:\n");

  for (int i = 0; i < NUM_GEN_REGISTERS; i++) {
    fprintf(output_stream, "X%02d\t=\t%016lx\n", i, program_state->registers[i].x);
  }

  fprintf(output_stream, "PC\t=\t%016lx\n", program_state->program_counter);

  fprintf(output_stream, "PSTATE\t:\t");
  fprintf(output_stream, program_state->pstate.neg_cond ? "N" : "-");
  fprintf(output_stream, program_state->pstate.zero_cond ? "Z" : "-");
  fprintf(output_stream, program_state->pstate.carry_cond ? "C" : "-");
  fprintf(output_stream, program_state->pstate.overflow_cond ? "V" : "-");

  fprintf(output_stream, "\nNon-zero memory:\n");

  for (int addr = 0; addr < MEM_SIZE; addr += 4) {
    int value = fetch_word(program_state, addr);

    if (value) {
      fprintf(output_stream, "0x%08x: 0x%08x\n", addr, value);
    }
  }
}
#include "data_types.h"





int main(int argc, char **argv) {
  FILE *output_stream;

  struct Program_State cpu;

  for (int i = 0; i < NUM_GEN_REGISTERS; i++) {
    cpu.registers[i].x = 0; 
  }

  cpu.program_counter = 0;
  cpu.pstate = (struct PSTATE_Reg) {0, 1, 0, 0}; // sets ZF to 1
  memset(cpu.memory, 0, sizeof(cpu.memory));

  if (argc == 1) {
    printerr("binary not provided");
    return EXIT_FAILURE;
  } else if (argc == 2) {
    // file_out not provided
    output_stream = stdout;
  } else if (argc == 3) {
    // file_out provided
    char *file_out = argv[2];
    output_stream = fopen(file_out, "w");
  }
  else {
    printerr("too many arguments provided");
    return EXIT_FAILURE;
  }

  char *file_in_name = argv[1];

  FILE *bin_file = fopen(file_in_name, "rb");

  if (bin_file == NULL) {
    printerr("binary does not exist");
    return EXIT_FAILURE;
  }

  char c;
  int i = 0;

	while ((c = fgetc(bin_file)) != EOF) {
    cpu.memory[i++] = c;
	}

  printState(&cpu, output_stream);
  return EXIT_SUCCESS;
}
