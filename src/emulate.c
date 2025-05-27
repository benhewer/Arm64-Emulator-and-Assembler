#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defs.h"
#include "emulate.h"
#include "utilities.h"
#include "fde_cycle.h"

int main(int argc, char **argv) {
  FILE *output_stream;

  Program_State cpu;

  for (int i = 0; i < NUM_GEN_REGISTERS; i++) {
    cpu.registers[i].x = 0; 
  }

  cpu.program_counter = 0;
  cpu.pstate = (PSTATE_Reg) {0, 1, 0, 0}; // sets ZF to 1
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

  /* char c; */
  /* int i = 0; */

  fseek(bin_file, 0, SEEK_END);
  long filesize = ftell(bin_file);
  rewind(bin_file);

  size_t bytes_read = fread(cpu.memory, 1, filesize, bin_file);

  fclose(bin_file);

  if (bytes_read != filesize) {
    printerr("Failed to read file");
    return EXIT_FAILURE;
  }


  while (1) {
    u32 fetched = fetch_word(&cpu, cpu.program_counter);

    if (fetched == 0x8a000000) {
      break;
    }

    cpu.program_counter += WORD_SIZE;
    decode(fetched, &cpu);
  }

  printState(&cpu, output_stream);

  return EXIT_SUCCESS;
}
