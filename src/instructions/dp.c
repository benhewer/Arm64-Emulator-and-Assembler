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
    if (sf == 0) {
        source &= 0xFFFFFFFF;
        operand &= 0xFFFFFFFF;
        result &= 0xFFFFFFFF;
    }

    return sign ? source >= operand : result < source;
}