#include <stdio.h>
#include <stdlib.h>
#include "data_types.h"

int main(int argc, char **argv) {
  FILE *output;
  
  if (argc == 1) {
    fprintf(stderr, "./emulate: <file_in> not provided");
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
    fprintf(stderr, "./emulate: too many arguments provided");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
