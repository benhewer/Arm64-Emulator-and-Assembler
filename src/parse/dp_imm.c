#include <stdlib.h>
#include "instruction_groups.h"
#include "utilities.h"
#include "mnemonics.h"
#include "parse/dp_imm.h"

typedef enum { arithmetic, wide_move } Instr_Type;

u32 parse_dp_imm(Node* tokens, Strmap* map, int unused);
static void set_cmp_cmn_instr(DP_Imm* dp_imm_instr, Node* tokens, u8 opc);
static void set_neg_negs_instr(DP_Imm* dp_imm_instr, Node* tokens, u8 opc);
static void set_dp_imm_instr(DP_Imm* dp_imm_instr, Node* tokens, u8 opc, Instr_Type instr_type);
static u32 get_arithmetic_operand(Node* tokens, int src_reg_idx);
static u32 get_wide_move_operand(Node* tokens);
static int read_reg_num(char *reg_name);


u32 parse_dp_imm(Node* tokens, Strmap* map, int unused) {
    DP_Imm dp_imm_instr;

    // Extract read type 32/64-bit
    dp_imm_instr.sf = (linkedlist_get(tokens, 1).value.reg[0] == 'w') ? 0 : 1;

    int mnemonic = linkedlist_get(tokens, 0).value.mnemonic;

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
        // Aliases
        case CMP:
            set_cmp_cmn_instr(&dp_imm_instr, tokens, 0x3);
            break;
        case CMN:
            set_cmp_cmn_instr(&dp_imm_instr, tokens, 0x1);
            break;
        case NEG:
            set_neg_negs_instr(&dp_imm_instr, tokens, 0x2);
            break;
        case NEGS:
            set_neg_negs_instr(&dp_imm_instr, tokens, 0x3);
            break;
        default:
            // error
            break;
    }

    return assemble_dp_imm(dp_imm_instr);
}

static void set_cmp_cmn_instr(DP_Imm* dp_imm_instr, Node* tokens, u8 opc) {
    // for compare, dest reg is set to zero reg
    int dest_reg_idx = ZERO_REG_ENC;

    dp_imm_instr->opc = opc;
    dp_imm_instr->rd = dest_reg_idx;

    dp_imm_instr->opi = 0x2;

    int src_reg_idx = read_reg_num(linkedlist_get(tokens, 1).value.reg);
    // operand token is at index 2
    Node* operand_token = tokens->next->next;
    dp_imm_instr->operand = get_arithmetic_operand(operand_token, src_reg_idx);
}

static void set_neg_negs_instr(DP_Imm* dp_imm_instr, Node* tokens, u8 opc) {
    int dest_reg_idx = read_reg_num(linkedlist_get(tokens, 1).value.reg);

    dp_imm_instr->opc = opc;
    dp_imm_instr->rd = dest_reg_idx;

    // for neg, src reg is set to zero reg
    int src_reg_idx = ZERO_REG_ENC;
    // operand is at index 2 of tokens
    Node* operand_token = tokens->next->next;
    dp_imm_instr->operand = get_arithmetic_operand(operand_token, src_reg_idx);
}

static void set_dp_imm_instr(DP_Imm* dp_imm_instr, Node* tokens, u8 opc, Instr_Type instr_type) {
    int dest_reg_idx = read_reg_num(linkedlist_get(tokens, 1).value.reg);
    
    dp_imm_instr->opc = opc;
    dp_imm_instr->rd = dest_reg_idx;

    int src_reg_idx;
    Node* operand_token;

    switch (instr_type) {
        case arithmetic:
            // the source reg will be stored in second index of tokens
            src_reg_idx = read_reg_num(linkedlist_get(tokens, 2).value.reg);
            operand_token = tokens->next->next->next;

            dp_imm_instr->opi = 0x2;
            dp_imm_instr->operand = get_arithmetic_operand(operand_token, src_reg_idx);
            break;
        case wide_move:
            // the operand will be stored in tokens second index
            operand_token = tokens->next->next;

            dp_imm_instr->opi = 0x5;
            dp_imm_instr->operand = get_wide_move_operand(operand_token);
            break;
        default:
            // error
            break;
    }
}

// receives tokens starting at operand, and it may contain optional shift tokens
static u32 get_arithmetic_operand(Node* tokens, int src_reg_idx) {
    // This token is optional and may not exist
    Node* shift_type_token = tokens->next;

    // by default (e.g. if no shift token) sh is 0
    u8 sh = 0;
    // imm12 will be stored in token 3 containing int literal
    u16 imm12 = linkedlist_get(tokens, 0).value.int_literal;
    // rn will be stored in token 2 containing reg
    u8 rn = src_reg_idx;

    // if there is a shift
    if (shift_type_token != NULL) {
        Token shift_value_token = shift_type_token->next->token;
        int shift_value = shift_value_token.value.int_literal;
        sh = shift_value / 12;
    }

    u32 operand = place(sh, 17, 17)   |
                  place(imm12, 5, 16) |
                  place(rn, 0, 4);


    return operand;
}

// receives tokens starting at operand, and it may contain optional shift tokens
static u32 get_wide_move_operand(Node* tokens) {
    Node* shift_type_token = tokens->next;

    // by default, (e.g. if no shift token) hw is 0
    u8 hw = 0;
    // imm16 will be stored in token 2 containing int literal
    u16 imm16 = linkedlist_get(tokens, 0).value.int_literal;

    if (shift_type_token != NULL) {
        Token shift_value_token = shift_type_token->next->token;
        int shift_value = shift_value_token.value.int_literal;
        hw = shift_value / 16;
    }

    u32 operand = place(hw, 16, 17)   |
                  place(imm16, 0, 15);

    return operand;
}

static int read_reg_num(char *reg_name) {
    return (atoi(reg_name + 1));
}
