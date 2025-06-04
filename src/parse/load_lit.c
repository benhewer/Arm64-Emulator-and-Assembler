#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../defs.h"
#include "../token.h"
#include "../map.h"
#include "../instruction_groups.h"
#include "../fde_cycle.h"
#include "../instructions/load_lit.h"
#include "load_lit.h"
#include "../utilities.h"
#include "../mnemonics.h"
#include "../linked_list.h"
#include "branch.h"

u32 parse_load_lit(Node *tokens, Strmap *symbol_table, int base_addr) {
    Load_Lit instr;

    Node *reg_node = linkedlist_advance(tokens);
    Node *literal_node = linkedlist_advance(reg_node);

    char *reg_str = reg_node->token.value.reg;
    int reg_index = atoi(reg_str + 1);
    int simm19 = parse_literal(literal_node->token, symbol_table);
    int offset = (simm19 - base_addr) / WORD_SIZE;

    instr.sf = reg_str[0] == 'x';
    instr.simm19 = offset;
    instr.rt = reg_index;

    return assemble_load_lit(instr);
}
