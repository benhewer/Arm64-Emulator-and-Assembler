#include "linked_list.h"
#include "map.h"
#include "defs.h"
#include "mnemonics.h"

#define BASE_ADDR_UNUSED 0

u32 parse(Node *tokens, Strmap *symbol_table, int base_addr, ParseFunc *parse_map);
u32 parse_dp(Node *tokens, Strmap *symbol_table, int base_addr);
u32 parse_sdt_ll(Node *tokens, Strmap *symbol_table, int base_addr);
