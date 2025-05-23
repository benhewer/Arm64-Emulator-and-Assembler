#include <stdio.h>
#include <stdlib.h>
#include "data_types.h"

void printerr(char *err_msg) {
  fprintf(stderr, "./emulate: %s\n", err_msg);
}

int main(int argc, char **argv) {
  

  FILE *output;
  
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

  while (c = getc(bin_file) != EOF) {
    cpu->memory[i] = c;
    i++; 
  }

  return EXIT_SUCCESS;
}
