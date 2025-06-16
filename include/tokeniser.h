#include "linked_list.h"
#include "map.h"

#define MAX_WORD_LENGTH 128

#define STR_EQ(a, b) strcmp(a, b) == 0

Node* tokenise(char* line, Strmap* mnemonic_tree);
