#include "linked_list.h"
#include "map.h"

#define MAX_WORD_LENGTH 128

// Tokenises a line of assembly code into a linked list of tokens
Node *tokenise(char *line, Strmap *mnemonic_tree);
