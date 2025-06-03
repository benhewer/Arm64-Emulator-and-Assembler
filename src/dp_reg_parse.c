#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utilities.h"
#include "instruction_groups.h"
#include "mnemonics.h"
#include "token.h"
#include "defs.h"

static int read_reg_num(char *reg_name) {
    return (atoi(reg_name + 1))
}

// sets rn, rd and rm registers in DP_Reg, as these are common for all DP_Reg instructions
static void set_reg1to3(DP_Reg *instr, Node *tokens) {
    Node *regarg = linkedlist_get(tokens, 1);
    instr->rd = read_reg_num(regarg.value.reg_name);
    regarg = linkedlist_advance(regarg);
    instr->rn = read_reg_num(regarg.value.reg_name);
    regarg = linkedlist_advance(regarg);
    isntr->rm = read_reg_num(regarg.value.reg_name);
}

// pre: *tokens points to the token BEFORE a possible shift
// returns the binary code for a shift
// if a shift is not being performed return -1
static int get_shift_type(Node *tokens) {
    Node *shift_token = linkedlist_advance(tokens);
    if (shift_token != NULL) {
        switch (shift_token.token.value.mnemonic) {
            case (LSL):
                return 0x0;
            case (LSR):
                return 0x1;
            case (ASR):
                return 0x2;
            case (ROR):
                return 0x3;
            default:
                return -1;
        }
    }
    return -1;
}

// sets the common DP_Reg attributes for all multiply type instructions
static void set_mul_properties(DP_Reg *instr, Node *tokens) {
    set_reg1to3(instr, tokens);
    instr->opc = 0;
    instr->M = 1;
    instr->opr = 0x8;
}

static void set_logical_properties(DP_Reg *instr, Node *tokens, int bit_24, int N) {
    set_reg1to3(instr, tokens);
    int shift_type = get_shift_type(linkedlist_get(tokens, 3));
    // bit24 + shift + N
    instr.opr = (bit_24 << 4) + (((shift_type == -1) ? 0 : shift_type) << 1) + N;
    // checks if a shift was defined in the assembly
    if (shift_type != -1) {
        instr.operand = linkedlist_get(tokens, 5).token.int_literal;
    } else {
        instr.operand = 0;
    }
}

// parses a given DP_Reg type instruction
// pre: *tokens represents a valid list of tokens for a dp_reg instruction
// post: returns a valid DP_Reg struct
DP_Reg parse_dp_reg(Node *tokens, Strmap *map) {
    DP_Reg dp_reg_instr;
    Node *tok;
    // Extract read type 32/64-bit
    dp_reg_instr.sf = (linkedlist_get(tokens, 1).value.reg[0] == 'w') ? 0 : 1;

    switch (tokens[0].value.mnemonic) {
    // madd/msub rd rn rm ra
    // ALIAS: mul/mneg
        case MADD:
            set_mul_properties(&dp_reg_instr, tokens);
            dp_reg_instr.operand = read_reg_num(linkedlist_get(tokens, 4).value.reg);
            break;
        case MSUB:
            set_mul_properties(&dp_reg_instr, tokens);
            // 0x20 sets bit 6 of operand to 1
            dp_reg_instr.operand = 0x20 + read_reg_num(linkedlist_get(tokens, 4).value.reg);
            break;
        case MUL:
            set_mul_properties(&dp_reg_instr, tokens);
            dp_reg_instr.operand = ZERO_REG_ENC;
            break;
        case MNEG:
            set_mul_properties(&dp_reg_instr, tokens);
            dp_reg_instr.operand = 0x20 + ZERO_REG_ENC;
            break;

    // and bic orr orn eor eon ands bics 
    // ALIASES: tst -> ands, mvn -> orn, mov -> orr 
        case AND:
            instr.opc = 0x0;
            set_logical_properties(&dp_reg_instr, tokens, 0, 0);
            break;
        case BIC:
            instr.opc = 0x0;
            set_logical_properties(&dp_reg_instr, tokens, 0, 1);
            break;
        case ORR:
            instr.opc = 0x1;
            set_logical_properties(&dp_reg_instr, tokens, 0, 0);
            break;
        case ORN:
            instr.opc = 0x1;
            set_logical_properties(&dp_reg_instr, tokens, 0, 1);
            break;
        case EOR:
            instr.opc = 0x2;
            set_logical_properties(&dp_reg_instr, tokens, 0, 0);
            break;
        case EON:
            instr.opc = 0x2;
            set_logical_properties(&dp_reg_instr, tokens, 0, 1);
            break;
        case ANDS:
            instr.opc = 0x3;
            set_logical_properties(&dp_reg_instr, tokens, 0, 0);
            break;
        case BICS:
            instr.opc = 0x3;
            set_logical_properties(&dp_reg_instr, tokens, 0, 1);
            break;
        case TST: // ands alias
            instr.opc = 0x3;
            instr.rd = ZERO_REG_ENC;

            // set register values
            tok = linkedlist_get(tokens, 1);
            instr.rn = read_reg_num(tok->token.value.reg);
            tok = linkedlist_advance(tok);
            instr.rm = read_reg_num(tok->token.value.reg);

            // set opc and operand
            int shift_type = get_shift_type(tok);
            instr.opc = 0 + ((shift_type == -1) ? 0 : shift_type) << 1 + 0;
            instr.operand = (shift_type == -1) ? 0 : linkedlist_advance(tok)->token.value.int_literal;

        case MVN: // orn alias
            instr.opc = 0x1;
            
            tok = linkedlist_advance(tokens);
            instr.rd = read_reg_num(tok->value.reg);
            instr.rn = ZERO_REG_ENC;
            tok = inkedlist_advance(tok);
            instr.rm = read_reg_num(tok->value.reg);

            int shift_type = get_shift_type(tok);
            instr.opc = 0 + ((shift_type == -1) ? 0 : shift_type) << 1 + 1;
            instr.operand = (shift_type == -1) ? 0 : linkedlist_advance(tok)->token.value.int_literal;

        case MOV: // orr alias
            instr.opc = 0x1;
            tok = linkedlist_advance(tok);
            instr.rd = read_reg_num(tok->value.reg);
            instr.rn = ZERO_REG_ENC;
            tok = linkedlist_advance(tok);
            instr.rm = read_reg_num(tok->value.reg);

            // should always be a shift type of -1, as the list ends after rm.
            int shift_type = get_shift_type(tok);
            instr.opc = 0 + ((shift_type == -1) ? 0 : shift_type) << 1 + 0;
            instr.operand = (shift_type == -1) ? 0 : linkedlist_advance(tok)->token.value.int_literal;

    // add adds sub subs
    // ALIASES: cmp -> subs, cmn -> adds, neg(s) -> sub(s)
    
    }

    return dp_reg_instr;
} 