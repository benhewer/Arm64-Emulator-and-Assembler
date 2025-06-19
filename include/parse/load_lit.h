#include "defs.h"
#include "linked_list.h"
#include "map.h"

/*
Parses a load literal instruction and generates the corresponding 32-bit
machine code
*/
u32 parse_load_lit(Node *tokens, Strmap *symbol_table, int base_addr);
