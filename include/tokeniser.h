#include "linked_list.h"
#include "map.h"

#define STR_NULL(str) str[0] == '\0'

Node* tokenise(char* line, Strmap* mnemonic_tree);