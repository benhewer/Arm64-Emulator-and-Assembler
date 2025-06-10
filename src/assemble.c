#include <stdio.h>
#include <stdlib.h>
#include "linked_list.h"
#include "mnemonic_tree.h"
#include "parse_map.h"
#include "map.h"
#include "tokeniser.h"
#include "parse.h"

#define MAX_LINES 100

int main(int argc, char **argv) {
  FILE *asm_file;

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
  long filesize = ftell(asm_file) + 1; // extra byte needed to store null byte
  rewind(asm_file);

  char *asm_contents = (char *) malloc(filesize);
  size_t bytes_read = fread(asm_contents, 1, filesize, asm_file);
  asm_contents[filesize - 1] = '\0';

  fclose(asm_file);

  if (bytes_read + 1 != filesize) {
    puts("./assemble: Failed to read file");
    return EXIT_FAILURE;
  }

  Strmap *mnemonic_tree = build_instruction_tree();

  char *contents = asm_contents;

  Node **tokens_list = (Node **) malloc(sizeof(Node) * MAX_LINES);
  int no_tokens = 0;

  while (*contents != '\0') {
    size_t line_length = 0;
    while (contents[line_length] != '\n' && contents[line_length] != '\0') {
      line_length++;
    }
    // make this newline or EOF the end of a string
    contents[line_length] = '\0';
    // sets line to be this new string
    char *line = contents;
    // offset contents to start of next line
    contents += line_length + 1;
    // remove indentation
    size_t i = 0;
    while (line[i] == ' ') {
      i++;
    }
    char* trimmed = line + i;
    // remove empty lines
    if (trimmed[0] == '\0') {
      continue;
    }

    Node* tokens = tokenise(trimmed, mnemonic_tree);
    tokens_list[no_tokens++] = tokens;
  }

  // First pass

  Strmap *symbol_table = make_empty_strmap();
  int base_addr = 0;

  for (int i = 0; i < no_tokens; i++) {
    Token token = tokens_list[i]->token;

    if (token.type == token_is_label) {
      symbol_table = strmap_add(symbol_table, token.value.label, base_addr);
    } else {
      base_addr += WORD_SIZE;
    }
  }

  strmap_dump(symbol_table);

  // Second pass
  
  ParseFunc *parse_map = build_parse_map();

  base_addr = 0;

  // Write to file
  FILE *binary_file = fopen(argv[2], "wb");

  if (binary_file == NULL) {
    puts("./assemble: cannot open binary file");
    return EXIT_FAILURE;
  }

  for (int i = 0; i < no_tokens; i++) {
    Node *tokens = tokens_list[i];
    u32 instr = parse(tokens, symbol_table, base_addr, parse_map);

    if (tokens->token.type != token_is_label) {
      printf("instr -> %08X\n", instr);
      fwrite(&instr, sizeof(u32), 1, binary_file);
      base_addr += WORD_SIZE;
    }

    linkedlist_free(tokens);
  }

  fclose(binary_file);

  free(asm_contents);
  strmap_free(mnemonic_tree);
  free(parse_map);
  strmap_free(symbol_table);
  free(tokens_list);

  return EXIT_SUCCESS;
}
