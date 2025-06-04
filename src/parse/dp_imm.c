#include "linked_list.h"
#include "instruction_groups.h"
#include "map.h"
#include "utilities.h"

DP_Imm parse_dp_imm(Node* tokens, Strmap* map) {
    DP_Imm dp_imm_instr;

    // Extract read type 32/64-bit
    dp_imm_instr.sf = (tokens[1].value.reg[0] == 'w') ? 0 : 1;

    int mnemonic = token[0].value.mnemonic;

    switch (mnemonic) {
        // Arithmetic
        case ADD:
            set_dp_imm_instr(&dp_imm_instr, tokens, 0x0, arithmetic);
            break;
        case ADDS:
            set_dp_imm_instr(&dp_imm_instr, tokens, 0x1, arithmetic);
            break;
        case SUB:
            set_dp_imm_instr(&dp_imm_instr, tokens, 0x2, arithmetic);
            break;
        case SUBS:
            set_dp_imm_instr(&dp_imm_instr, tokens, 0x3, arithmetic);
            break;
        // Wide Move
        case MOVN:
            set_dp_imm_instr(&dp_imm_instr, tokens, 0x0, wide_move);
            break;
        case MOVZ:
            set_dp_imm_instr(&dp_imm_instr, tokens, 0x2, wide_move);
            break;
        case MOVK:
            set_dp_imm_instr(&dp_imm_instr, tokens, 0x3, wide_move);
            break;
    }

    return dp_imm_instr;
}

void set_dp_imm_instr(DP_Imm* dp_imm_instr, Node* tokens, u8 opc, Instr_Type instr_type) {
    int dest_reg_idx = read_reg_num(token[1].value.reg);
    
    dp_imm_instr->opc = opc;
    dp_imm_instr->rd = dest_reg_idx;

    switch (instr_type) {
        case arithmetic:
            dp_imm_instr->opi = 0x2;
            dp_imm_instr->operand = get_arithmetic_operand(tokens);
            break;
        case wide_move:
            dp_imm_instr->opi = 0x5;
            dp_imm_instr->operand = get_wide_move_operand(tokens);
            break;
        default:
            // error
            break;
    }
}

u32 get_arithmetic_operand(Node* tokens) {
    // This token is optional and may not exist
    Node* shift_type_token = linkedlist_advance(tokens[3]);

    // by default (e.g. if no shift token) sh is 0
    u8 sh = 0;
    // imm12 will be stored in token 3 containing int literal
    u16 imm12 = tokens[3].value.int_literal;
    // rn will be stored in token 2 containing reg
    u8 rn = read_reg_num(linkedlist_get(tokens, 2).value.reg);

    // if there is a shift
    if (shift_type_token != NULL) {
        Token shift_value_token = linkedlist_advance(shift_type_token)->token;
        int shift_value = shift_value_token.value.int_literal;
        sh = shift_value / 12;
    }

    u32 operand = place(sh, 17, 17)   |
                  place(imm12, 5, 16) |
                  place(rn, 0, 4);

    return operand;
}

u32 get_wide_move_operand(Node* tokens) {
    Node* shift_type_token = linkedlist_advance(tokens[2]);

    // by default, (e.g. if no shift token) hw is 0
    u8 hw = 0;
    // imm16 will be stored in token 2 containing int literal
    u8 imm16 = tokens[2].value.int_literal;

    if (shift_type_token != NULL) {
        Token shift_value_token = linkedlist_advance(shift_type_token)->token;
        int shift_value = shift_value_token.value.int_literal;
        u8 hw = shift_value / 16;
    }

    u32 operand = place(hw, 16, 17)   |
                  place(imm16, 0, 15)

    return operand;
}

typedef enum { arithmetic, wide_move } Instr_Type;

static int read_reg_num(char *reg_name) {
    return (atoi(reg_name + 1));
}