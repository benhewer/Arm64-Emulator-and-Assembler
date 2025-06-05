#include "linked_list.h"
#include "map.h"
#include "defs.h"
#include "parse_map.h"

u32 parse(Node *tokens, Strmap *symbol_table, int base_addr, ParseFunc *parse_map);
u32 parse_dp(Node *tokens, Strmap *symbol_table, int base_addr);
u32 parse_sdt_ll(Node *tokens, Strmap *symbol_table, int base_addr);
