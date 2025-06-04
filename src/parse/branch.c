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
#include "../utilities.h"
#include "../mnemonics.h"
#include "../linked_list.h"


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

u32 parse_branch(Node *tokens, Strmap *symbol_table, int base_addr) {
    Branch instr;
    int mnemonic = linkedlist_get(tokens, 0).value.mnemonic;

    if (mnemonic == BR) {
        int reg_index = atoi(linkedlist_advance(tokens)->token.value.reg + 1);
        u32 operand = place(0x87C0, 10, 25) | place(reg_index, XN_START, XN_END);
        instr.flag = BRANCH_REGISTER;
        instr.operand = operand;
    } else if (mnemonic == B) {
        instr.flag = BRANCH_UNCONDITIONAL;
        int lit = parse_literal(linkedlist_get(tokens, 1), symbol_table);
        instr.operand = (lit - base_addr) / WORD_SIZE;
    } else {
        // b.cond

        instr.flag = BRANCH_CONDITIONAL;
        int cond;

        switch (mnemonic) {
            case BEQ:   cond = BRANCH_EQ; break;
            case BNE:   cond = BRANCH_NE; break;
            case BGE:   cond = BRANCH_GE; break;
            case BLT:   cond = BRANCH_LT; break;
            case BGT:   cond = BRANCH_GT; break;
            case BLE:   cond = BRANCH_LE; break;
            case BAL:   cond = BRANCH_AL; break;
        }

        int simm19 = parse_literal(linkedlist_get(tokens, 1), symbol_table);
        int offset = (simm19 - base_addr) / WORD_SIZE;
        instr.operand = place(offset, SIMM19_START, SIMM19_END) | place(cond, 0, 4);
    }

    return assemble_branch(instr);
}
