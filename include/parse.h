#include "linked_list.h"
#include "map.h"
#include "defs.h"
#include "mnemonics.h"

#define BASE_ADDR_UNUSED 0

// Parses a generic token list, delegating to the correct handler based on
// whether it's an instruction, directive or label
u32 parse(Node *tokens, Strmap *symbol_table, int base_addr, ParseFunc *parse_map);

// Parses data processing instruction, selects dp_reg or dp_imm, depending on
// the given list of tokens
u32 parse_dp(Node *tokens, Strmap *symbol_table, int unused);

// Parses single data transfer or load literal instructions, depending on the
// given list of tokens
u32 parse_sdt_ll(Node *tokens, Strmap *symbol_table, int base_addr);
