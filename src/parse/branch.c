#include "defs.h"
#include "token.h"
#include "map.h"
#include "instruction_groups.h"
#include "instructions/branch.h"
#include "parse/branch.h"
#include "utilities.h"
#include "mnemonics.h"
#include "linked_list.h"


u32 parse_literal(Token token, Strmap *symbol_table) {
    switch (token.type) {
        // if literal is label then retrieve memory address from symbol_table
        case token_is_label:
            return strmap_get(symbol_table, token.value.label);
        // if literal is an int_literal then return int_literal value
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
        // unconditional branch to a register address
        int reg_index = read_reg_num(linkedlist_advance(tokens)->token.value.reg);
        u32 operand = place(0x87C0, 10, 25) | place_field(reg_index, XN);
        instr.flag = BRANCH_REGISTER;
        instr.operand = operand;
    } else if (mnemonic == B) {
        // unconditional branch to a literal  
        instr.flag = BRANCH_UNCONDITIONAL;
        int lit = parse_literal(linkedlist_get(tokens, 1), symbol_table);
        instr.operand = (lit - base_addr) / WORD_SIZE;
    } else {
        // all other b.cond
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
        instr.operand = place_field(offset, SIMM19) | place(cond, 0, 4);
    }

    return assemble_branch(instr);
}
