#include "linked_list.h"
#include "instruction_groups.h"
#include "map.h"
#include "utilities.h"

DP_Imm parse_dp_imm(Node* tokens, Strmap* map) {
    DP_Imm dp_imm_instr;

    // Extract read type 32/64-bit
    dp_imm_instr.sf = (tokens[1].value.reg[0] == 'w') ? 0 : 1;

    int mnemonic = token[0].value.mnemonic;
    int dest_reg_idx = read_reg_num(token[1].value.reg);

    switch (mnemonic) {
        // Arithmetic
        case ADD:
            dp_imm_instr.opc = 0x0;
            dp_imm_instr.opi = 0x2;
            dp_imm_instr.operand = get_arithmetic_operand(tokens);
            dp_imm_instr.rd = dest_reg_idx;
            break;
        case ADDS:
            dp_imm_instr.opc = 0x1;
            dp_imm_instr.opi = 0x2;
            dp_imm_instr.operand = get_arithmetic_operand(tokens);
            dp_imm_instr.rd = dest_reg_idx;
            break;
        case SUB:
            dp_imm_instr.opc = 0x2;
            dp_imm_instr.opi = 0x2;
            dp_imm_instr.operand = get_arithmetic_operand(tokens);
            dp_imm_instr.rd = dest_reg_idx;
            break;
        case SUBS:
            dp_imm_instr.opc = 0x3;
            dp_imm_instr.opi = 0x2;
            dp_imm_instr.operand = get_arithmetic_operand(tokens);
            dp_imm_instr.rd = dest_reg_idx;
            break;
        // Wide Move
        case MOVN:
            dp_imm_instr.opc = 0x0;
            dp_imm_instr.opi = 0x5;
            dp_imm_instr.operand = get_operand();
            dp_imm_instr.rd = dest_reg_idx;
        case MOVZ:
            dp_imm_instr.opc = 0x2;
            dp_imm_instr.opi = 0x5;
            dp_imm_instr.operand = get_operand();
            dp_imm_instr.rd = dest_reg_idx;
        case MOVK:
            dp_imm_instr.opc = 0x3;
            dp_imm_instr.opi = 0x5;
            dp_imm_instr.operand = get_operand();
            dp_imm_instr.rd = dest_reg_idx;
    }
}

u32 get_arithmetic_operand(Node* tokens) {
    // These tokens are optional and may not exist
    Node* shift_type_token = linkedlist_advance(tokens[3]);

    u8 sh = 0;
    // imm12 will be stored in token 3 containing int literal
    u16 imm12 = linkedlist_get(tokens, 3).value.int_literal;
    // rn will be stored in token 2 containing reg
    u8 rn = read_reg_num(linkedlist_get(tokens, 2).value.reg);

    // if there is a shift
    if (shift_type_token != NULL) {
        Token shift_value_token = linkedlist_advance(shift_type_token)->token;
        int shift_value = shift_value_token.value.int_literal;
        sh = shift_value == 12 ? 1 : 0;
    }

    u32 operand = place(sh, 18, 18)   |
                  place(imm12, 5, 17) |
                  place(rn, 0, 4);

    return operand;
}

static int read_reg_num(char *reg_name) {
    return (atoi(reg_name + 1));
}