#include "defs.h"
#include "map.h"
#include "linked_list.h"
#include "token.h"

/*
Parses a (linked) list of tokens, representing a literal value (a label or an
immediate integer literal value, to get its corresponding value. The symbol
table is used for resolving labels 
*/
u32 parse_literal(Token token, Strmap *symbol_table);

/*
Parses a branch instruction from a linked list of tokens, calculates the target
address and generates the corresponding 32-bit machine code encoding
*/
u32 parse_branch(Node *tokens, Strmap *symbol_table, int base_addr);
