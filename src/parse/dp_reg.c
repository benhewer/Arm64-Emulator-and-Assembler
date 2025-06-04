#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../utilities.h"
#include "../map.h"
#include "../linked_list.h"
#include "../instruction_groups.h"
#include "../mnemonics.h"
#include "../token.h"
#include "../defs.h"

static int read_reg_num(char *reg_name) {
    return (atoi(reg_name + 1));
}

// sets rn, rd and rm registers in DP_Reg, as these are common for all DP_Reg instructions
static void set_reg1to3(DP_Reg *instr, Node *tokens) {
    // linked list items 2,3,4 correspond to rd, rn, rm 
    Node *regarg = linkedlist_advance(tokens);
    instr->rd = read_reg_num(regarg->token.value.reg);
    regarg = linkedlist_advance(regarg);
    instr->rn = read_reg_num(regarg->token.value.reg);
    regarg = linkedlist_advance(regarg);
    instr->rm = read_reg_num(regarg->token.value.reg);
}

// pre: *tokens points to the token BEFORE a possible shift
// returns the binary code for a shift
// if a shift is not being performed return -1
static int get_shift_type(Node *tokens) {
    Node *shift_token = linkedlist_advance(tokens);
    if (shift_token != NULL) {
        switch (shift_token->token.value.mnemonic) {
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

// pre: *tokens points to the token BEFORE a possible shift
static void set_opr_operand(DP_Reg *instr, Node *tokens, int bit_24, int N) {
    int shift_type = get_shift_type(tokens);
    instr->opr = (bit_24 << 4) + (((shift_type == -1) ? 0 : shift_type) << 1) + N;
    instr->operand = (shift_type == -1) ? 0 : linkedlist_advance(linkedlist_advance(tokens))->token.value.int_literal;
}

// sets the common DP_Reg attributes for all multiply type instructions
static void set_mul_properties(DP_Reg *instr, Node *tokens) {
    set_reg1to3(instr, tokens);
    instr->opc = 0;
    instr->M = 1;
    instr->opr = 0x8;
}
// handles setting all required properties for mvn and mov instructions
static void mvn_mov_propeties(DP_Reg *instr, Node *tokens, int N) {
    instr->opc = 0x1;

    Node *tok = linkedlist_advance(tokens);
    instr->rd = read_reg_num(tok->token.value.reg);
    instr->rn = ZERO_REG_ENC;
    tok = linkedlist_advance(tok);
    instr->rm = read_reg_num(tok->token.value.reg);

    set_opr_operand(instr, tok, 0, N);
}

static void cmp_cmn_properties(DP_Reg *instr, Node *tokens) {
    instr->rd = ZERO_REG_ENC;
    Node *tok = linkedlist_advance(tokens);
    instr->rn = read_reg_num(tok->token.value.reg);
    tok = linkedlist_advance(tok);
    instr->rm = read_reg_num(tok->token.value.reg);
    set_opr_operand(instr, tok, 1, 0);
}

static void neg_negs_properties(DP_Reg *instr, Node *tokens) {
    Node *tok = linkedlist_advance(tokens);
    instr->rd = read_reg_num(tok->token.value.reg);
    instr->rn = ZERO_REG_ENC;
    tok = linkedlist_advance(tok);
    instr->rm = read_reg_num(tok->token.value.reg);
    set_opr_operand(instr, tok, 1, 0);
}

static void set_logicarith_properties(DP_Reg *instr, Node *tokens, int bit_24, int N) {
    set_reg1to3(instr, tokens);
    set_opr_operand(instr, linkedlist_advance(linkedlist_advance(linkedlist_advance(tokens))), bit_24, N);
}

// parses a given DP_Reg type instruction
// pre: *tokens represents a valid list of tokens for a dp_reg instruction
// post: returns a valid DP_Reg struct
u32 parse_dp_reg(Node *tokens, Strmap *map, int unused) {
    DP_Reg dp_reg_instr;
    // Extract read type 32/64-bit
    dp_reg_instr.sf = (linkedlist_get(tokens, 1).value.reg[0] == 'w') ? 0 : 1;

    // easier to set to 0 here, then set to 1 if its a multiply type instr
    dp_reg_instr.M = 0;

    switch (tokens->token.value.mnemonic) {

    // MULTIPLY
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
            // 0b100000 | ZERO_REG_ENC equivalent 
            dp_reg_instr.operand = -1;
            break;

    // LOGICAL
    // and bic orr orn eor eon ands bics 
    // ALIASES: tst -> ands, mvn -> orn, mov -> orr 
        case AND:
            dp_reg_instr.opc = 0x0;
            set_logicarith_properties(&dp_reg_instr, tokens, 0, 0);
            break;
        case BIC:
            dp_reg_instr.opc = 0x0;
            set_logicarith_properties(&dp_reg_instr, tokens, 0, 1);
            break;
        case ORR:
            dp_reg_instr.opc = 0x1;
            set_logicarith_properties(&dp_reg_instr, tokens, 0, 0);
            break;
        case ORN:
            dp_reg_instr.opc = 0x1;
            set_logicarith_properties(&dp_reg_instr, tokens, 0, 1);
            break;
        case EOR:
            dp_reg_instr.opc = 0x2;
            set_logicarith_properties(&dp_reg_instr, tokens, 0, 0);
            break;
        case EON:
            dp_reg_instr.opc = 0x2;
            set_logicarith_properties(&dp_reg_instr, tokens, 0, 1);
            break;
        case ANDS:
            dp_reg_instr.opc = 0x3;
            set_logicarith_properties(&dp_reg_instr, tokens, 0, 0);
            break;
        case BICS:
            dp_reg_instr.opc = 0x3;
            set_logicarith_properties(&dp_reg_instr, tokens, 0, 1);
            break;
        case TST: // ands alias
            // tst is mostly unique compared to other instructions
            dp_reg_instr.opc = 0x3;

            // set register values
            Node *tok;

            dp_reg_instr.rd = ZERO_REG_ENC;
            tok = linkedlist_advance(tokens);
            dp_reg_instr.rn = read_reg_num(tok->token.value.reg);
            tok = linkedlist_advance(tok);
            dp_reg_instr.rm = read_reg_num(tok->token.value.reg);

            // set opr and operand
            set_opr_operand(&dp_reg_instr, tok, 0, 0);
            break;

        case MVN: // orn alias
            mvn_mov_propeties(&dp_reg_instr, tokens, 1);
            break;

        case MOV: // orr alias
            mvn_mov_propeties(&dp_reg_instr, tokens, 0);
            break;
    
    // ARITHMETIC
    // add adds sub subs
    // ALIASES: cmp -> subs, cmn -> adds, neg(s) -> sub(s)
        case ADD:
            dp_reg_instr.opc = 0x0;
            set_logicarith_properties(&dp_reg_instr, tokens, 1, 0);
            break;
        case ADDS:
            dp_reg_instr.opc = 0x1;
            set_logicarith_properties(&dp_reg_instr, tokens, 1, 0);
            break;
        case SUB:
            dp_reg_instr.opc = 0x2;
            set_logicarith_properties(&dp_reg_instr, tokens, 1, 0);
            break;
        case SUBS:
            dp_reg_instr.opc = 0x3;
            set_logicarith_properties(&dp_reg_instr, tokens, 1, 0);
            break;
        case CMP: // subs alias
            dp_reg_instr.opc = 0x3;

            cmp_cmn_properties(&dp_reg_instr, tokens);
            break;
        case CMN: // adds alias
            dp_reg_instr.opc = 0x1;

            cmp_cmn_properties(&dp_reg_instr, tokens);
            break;
        case NEG: // sub alias
            dp_reg_instr.opc = 0x2;

            neg_negs_properties(&dp_reg_instr, tokens);
            break;
        case NEGS: // subs alias
            dp_reg_instr.opc  = 0x3;

            neg_negs_properties(&dp_reg_instr, tokens);
            break;
    }

    return assemble_dp_reg(dp_reg_instr);
} 