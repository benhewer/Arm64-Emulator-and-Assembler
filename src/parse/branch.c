#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../defs.h"
#include "../token.h"
#include "../map.h"
#include "../instruction_groups.h"
#include "../fde_cycle.h"
#include "../instructions/branch.h"
#include "branch.h"


u32 parse_literal(Token token, Strmap *symbol_table) {
    switch (token.type) {
        case token_is_label:
            return strmap_get(symbol_table, token.value.label);
        case token_is_int_literal:
            return token.value.int_literal;
        default:
            // Error !!!
            return -1;
    }
}

u32 parse_branch(Token *tokens, Strmap *symbol_table, int base_addr) {
    Branch instr;
    char *mnemonic = tokens[0].value.mnemonic;


    if (str_eq(mnemonic, "br")) {
        int reg_index = atoi(tokens[1].value.reg + 1);
        printf("reg_index: %d", reg_index);
        u32 operand = place(0x87C0, 10, 25) | place(reg_index, XN_START, XN_END);
        instr.flag = BRANCH_REGISTER;
        instr.operand = operand;
    } else if (str_eq(mnemonic, "b")) {
        instr.flag = BRANCH_UNCONDITIONAL;
        instr.operand = parse_literal(tokens[1], symbol_table);
    } else {
        // b.cond

        char *cond_keys[] = {"eq", "ne", "ge", "lt", "gt", "le", "al"};
        int cond_vals[] = {BRANCH_EQ, BRANCH_NE, BRANCH_GE, BRANCH_LT, BRANCH_GT, BRANCH_LE, BRANCH_AL};
        Strmap *BRANCH_COND_MAP = strmap_from_list(cond_keys, cond_vals, 7);

        instr.flag = BRANCH_CONDITIONAL;
        char *cond_str = strchr(mnemonic, '.') + 1;
        int cond = strmap_get(BRANCH_COND_MAP, cond_str);
        int simm19 = parse_literal(tokens[1], symbol_table);
        int offset = (simm19 - base_addr) / WORD_SIZE;
        instr.operand = place(offset, SIMM19_START, SIMM19_END) | place(cond, 0, 4);
    }

    return assemble_branch(instr);
}
