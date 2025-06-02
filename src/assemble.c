#include <stdio.h>
#include <stdlib.h>
#include "defs.h"
#include "utilities.h"

int main(int argc, char **argv) {
  FILE *asm_file;
  /* FILE *bin_file; */

  if (argc == 1) {
    puts("./assemble: no input files");
    return EXIT_FAILURE;
  } else if (argc == 2) {
    puts("./assemble: no output file provided");
    return EXIT_FAILURE;
  } else if (argc > 3) {
    puts("./assemble: too many arguments provided");
    return EXIT_FAILURE;
  }

  char *asm_file_name = argv[1];
  asm_file = fopen(asm_file_name, "r");

  if (asm_file == NULL) {
    printf("./assemble: cannot find %s\n", asm_file_name);
    return EXIT_FAILURE;
  }

  fseek(asm_file, 0, SEEK_END);
  long filesize = ftell(asm_file);
  rewind(asm_file);

  char *asm_contents = (char *) malloc(filesize); // might need to +1 for '\0' idk
  size_t bytes_read = fread(asm_contents, 1, filesize, asm_file);

  fclose(asm_file);

  if (bytes_read != filesize) {
    puts("./assemble: Failed to read file");
    return EXIT_FAILURE;
  }
  puts("File contents:");
  printf("%s\n", asm_contents);

  free(asm_contents);

  return EXIT_SUCCESS;
}
