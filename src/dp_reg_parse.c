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

static void set_mul_properties(DP_Reg *instr) {
    instr->opc = 0;
    instr->M = 1;
    instr->opr = 0x8;
    isntr->rm = read_reg_num(tokens[3].value.reg_name);
    instr->rn = read_reg_num(tokens[2].value.reg_name);
    instr->rd = read_reg_num(tokens[1].value.reg_name);
}


// parses a given DP_Reg type instruction
// pre: *tokens represents a valid list of tokens for a dp_reg instruction
// post: returns a valid DP_Reg struct
DP_Reg parse_dp_reg(Token *tokens,  _) {
    DP_Reg dp_reg_instr;
    // Extract read type 32/64-bit
    dp_reg_instr.sf = (tokens[1].value.reg[0] == 'w') ? 0 : 1;

    switch (tokens[0].value.mnemonic) {
    // madd/msub rd rn rm ra
    // ALIAS: mul/mneg
        case MADD:
            set_mul_properties(&dp_reg_instr);
            dp_reg_instr.operand = read_reg_num(tokens[4].value.reg);
            break;
        case MSUB:
            set_mul_properties(&dp_reg_instr);
            // 0x20 sets bit 6 of operand to 1
            dp_reg_instr.operand = 0x20 + read_reg_num(tokens[4].value.reg);
            break;
        case MUL:
            set_mul_properties(&dp_reg_instr);
            dp_reg_instr.operand = ZERO_REG_ENC;
            break;
        case MNEG:
            set_mul_properties(&dp_reg_instr);
            dp_reg_instr.operand = 0x20 + ZERO_REG_ENC;
            break;

    // and bic orr orn eor eon ands bics 
    // ALIASES: tst -> ands, mvn -> orn, mov -> orr 

    

    // add adds sub subs
    // ALIASES: cmp -> subs, cmn -> adds, neg(s) -> sub(s)
    
    }

    return dp_reg_instr;
} 