#include <assert.h>
#include <stdlib.h>
#include "defs.h"
#include "token.h"
#include "map.h"
#include "instruction_groups.h"
#include "instructions/load_lit.h"
#include "parse/load_lit.h"
#include "linked_list.h"
#include "parse/branch.h"

u32 parse_load_lit(Node *tokens, Strmap *symbol_table, int base_addr) {
    Load_Lit instr;

    Node *reg_node = linkedlist_advance(tokens);
    Node *literal_node = linkedlist_advance(reg_node);

    char *reg_str = reg_node->token.value.reg;
    int reg_index = read_reg_num(reg_str);
    int simm19 = parse_literal(literal_node->token, symbol_table);
    int offset = (simm19 - base_addr) / WORD_SIZE;

    instr.sf = reg_str[0] == 'x';
    instr.simm19 = offset;
    instr.rt = reg_index;

    return assemble_load_lit(instr);
}
