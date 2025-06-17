#include "defs.h"
#include "map.h"
#include "linked_list.h"
#include "token.h"

u32 parse_literal(Token token, Strmap *symbol_table);
u32 parse_branch(Node *tokens, Strmap *symbol_table, int base_addr);
