#include "linked_list.h"
#include "instruction_groups.h"
#include "map.h"

DP_Imm parse_dp_imm(Node* tokens, Strmap* map) {
    DP_Imm dp_imm_instr;

    // Extract read type 32/64-bit
    dp_imm_instr.sf = (linkedlist_get(tokens, 1).value.reg[0] == 'w') ? 0 : 1;

    int mnemonic = token[0].value.mnemonic;
    int dest_reg_idx = get_reg(token[1].value.reg);

    // token[0] is the mnemonic
    switch (mnemonic) {
        case ADD:
            dp_imm_instr.opc = 0x0;
            dp_imm_instr.opi = 0x2;
            dp_imm_instr.operand = get_operand();
            dp_imm_instr.rd = dest_reg_idx;
            break;
        case ADDS:
            dp_imm_instr.opc = 0x1;
            dp_imm_instr.opi = 0x2;
            dp_imm_instr.operand = get_operand();
            dp_imm_instr.rd = dest_reg_idx;
            break;
        case SUB:
            dp_imm_instr.opc = 0x2;
            dp_imm_instr.opi = 0x2;
            dp_imm_instr.operand = get_operand();
            dp_imm_instr.rd = dest_reg_idx;
            break;
        case SUBS:
            dp_imm_instr.opc = 0x3;
            dp_imm_instr.opi = 0x2;
            dp_imm_instr.operand = get_operand();
            dp_imm_instr.rd = dest_reg_idx;
            break;
        case MOVN:

        case MOVZ:

        case MOVK:
    }
}