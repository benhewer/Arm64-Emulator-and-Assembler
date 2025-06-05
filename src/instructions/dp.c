#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"
#include "dp_reg.h"
#include "dp.h"
#include <stdbool.h>

Arithmetic_Op get_arithmetic_op(i32 operand) {
    Arithmetic_Op arithmetic_op;
    // operand is 18 bits long
    // sh is bit 17
    arithmetic_op.sh = extract_bits(operand, 17, 17);
    // imm12 is bits 16-5
    arithmetic_op.imm12 = extract_bits(operand, 5, 16);
    // rn is bits 4-0
    arithmetic_op.rn = extract_bits(operand, 0, 4);
    return arithmetic_op;
}

bool calc_carry(u64 source, u64 operand, u64 result, bool sign, u8 sf) {
    // when target reg is 32 bits
    if (sf == 0) {
        source &= 0xFFFFFFFF;
        operand &= 0xFFFFFFFF;
        result &= 0xFFFFFFFF;
    }

    return sign ? source >= operand : result < source;
}

void dp_add(i64 source, i64 operand, int rd, u8 sf, u8 opc, Program_State *prg) {
    // opc is a 2 bit value
    // lsb determines if we add or subtract
    // msb determines if we set flags or not

    bool sign = (opc >> 1) & 1;
    bool set_flags = opc & 1;

    // decides sign of operand and generates result
    i64 s_operand = sign ? -operand : operand;
    i64 result = source + s_operand;

    // writes the result to destination register
    write_reg(prg->registers, rd, result, sf);

    bool carry_cond = calc_carry((u64) source, (u64) operand, (u64) result, sign, sf);
    bool overflow_cond = (source > 0 && s_operand > 0 && result < 0) || // addition
                         (source < 0 && s_operand < 0 && result > 0);   // subtraction

    // sets flags for the instructions that need flag setting
    if (set_flags) {
        set_nz_flags(prg, result, sf);
        prg->pstate.carry_cond = carry_cond;
        prg->pstate.overflow_cond = overflow_cond;
    }
}