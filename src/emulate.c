#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "data_types.h"

#define NUM_GEN_REGISTERS 31 
#define MEM_SIZE 2 << 20 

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

int main(int argc, char **argv) {
  FILE *output;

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
    output = stdout;
  } else if (argc == 3) {
    // file_out provided
    char *file_out = argv[2];
    output = fopen(file_out, "w");
  }
  else {
    printerr("too many arguments provided");
    return EXIT_FAILURE;
  }

  char *file_in_name = argv[1];

  FILE *bin_file = fopen(file_in_name, "r");

  if (bin_file == NULL) {
    printerr("binary does not exist");
    return EXIT_FAILURE;
  }

  int i = 0;

  for (u8 c = getc(bin_file); c != EOF; i++) {
    cpu.memory[i] = c;
  }

  output++; // needed or gcc -Wall ... will say output is unused
  return EXIT_SUCCESS;
}
