#include <stdio.h>
#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"
#include "dp_reg.h"
#include <stdbool.h>

i64 shift_val(int shift, i64 m, i8 operand, int sf) {
    u64 m_trunc = sf == 0 ? (u32) m : (u64) m;
    // when shifting an unsigned value: logical
    // when shifting a signed value: arithmetic
    switch (shift) {
        case 0b00: // lsl
            return m << operand;
        case 0b01: // lsr
            return m_trunc >> operand;
        case 0b10: // asr
            return m >> operand;
        default:
            // Error...
    }
    // todo condition flags
    return m;
}

typedef struct {
    u8 sh     : 1;
    u16 imm12 : 12;
    u16 rn    : 5;
} Arithmetic_Op;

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

void add_reg(DP_Reg instr, i64 operand, bool sign, bool set_flags, Program_State* prg) {
    bool signed_OF_UF;

    Register rsrc = prg->registers[instr.rn];

    Register *registers = prg->registers;
    u8 sf = instr.sf;

    i64 source = read_reg(&rsrc, sf);

    i64 result;

    if (sign) {
        result = source - operand;
    } else {
        result = source + operand;
    }

    i64 s_source = (sf == 0) ? (int32_t)source : (int64_t)source;
    i64 s_operand = (sf == 0) ? (int32_t)operand : (int64_t)operand;
    i64 s_result = (sf == 0) ? (int32_t)result : (int64_t)result;

    if (sign) {
        s_operand = -s_operand;
    }
    
    signed_OF_UF = ((s_source > 0 && s_operand > 0 && s_result < 0) ||
                    (s_source < 0 && s_operand < 0 && s_result > 0));

    write_reg(registers, instr.rd, result, sf);
    bool carry_cond = calc_carry((u64) source, (u64) operand, (u64)result, sign, sf);

    signed_OF_UF = false;

    if (set_flags) {
        PSTATE_Reg* pstate = &prg->pstate;

        set_nz_flags(prg, result, sf);
        pstate->carry_cond = carry_cond;
        pstate->overflow_cond = signed_OF_UF;
    }
}

void arith_exec(Program_State *prg, DP_Reg instr, i64 op2) {
    switch (instr.opc) {
        // add
        case 0b00:
            add_reg(instr, op2, false, false, prg);
            break;
        // adds (add and set flags)
        case 0b01:
            add_reg(instr, op2, false, true, prg);
            break;
        // sub
        case 0b10:
            add_reg(instr, op2, true, false, prg);
            break;
        // subs (sub and set flags)
        case 0b11:
            add_reg(instr, op2, true, true, prg);
            break;
        default:
            // should never be reached
            break;
    }
}

void logical_exec(Program_State* prg, DP_Reg instr, i64 op2) {
    Register* n = &prg->registers[instr.rn];

    i64 n_val = read_reg(n, instr.sf);
    u64 result;

    int concat = (instr.opc << 1) | (instr.opr & 1); // concat opc to N

    switch (concat) {
        case 0b000:
            result = n_val & op2;
            break;
        case 0b001:
            result = n_val & ~op2;
            break;
        case 0b010:
            result = n_val | op2;
            break;
        case 0b011:
            result = n_val | ~op2;
            break;
        case 0b100:
            result = n_val ^ op2;
            break;
        case 0b101:
            result = n_val ^ ~op2;
            break;
        case 0b110:
            result = n_val & op2;
            break;
        case 0b111:
            result = n_val & ~op2;
            break;
        default:
            // Error...
    }

    write_reg(prg->registers, instr.rd, result, instr.sf);

    if (concat == 0b110 || concat == 0b111) {
        prg->pstate.neg_cond = (result >> (instr.sf ? 63 : 31)) & 1;
        prg->pstate.carry_cond = 0;
        prg->pstate.overflow_cond = 0;
        prg->pstate.zero_cond = result == 0;
    }
}

void multiply_exec(Program_State* prg, DP_Reg instr) {
    u8 x = instr.operand >> 5;
    u8 ra = instr.operand & 0b11111;

    i64 product = read_reg(&prg->registers[instr.rn], instr.sf) * read_reg(&prg->registers[instr.rm], instr.sf);

    if (x) {
        product *= -1;
    }

    write_reg(
        prg->registers,
        instr.rd,
        read_reg(&prg->registers[ra], instr.sf) + product,
        instr.sf
    );
}

void exec_dp_reg(Program_State* prg, DP_Reg instr) {
    Register* m = &prg->registers[instr.rm];

    int shift = extract_shift(instr.opr);
    u64 op2 = shift_val(shift, read_reg(m, instr.sf), instr.operand, instr.sf);
    
    if (!(instr.M)) {
        if (!(instr.opr & 1) && (instr.opr >> 3)) {
            /* prg->pstate.carry_cond = get_carry_arith_exec(m->x, shift, instr.operand, instr.sf); */
            arith_exec(prg, instr, op2);
        }
        else if (!(instr.opr >> 3)) {
            if (shift == 0b11) {
                // do ror, as shift_val will not handle ror
                int read_size = (instr.sf == 0) ? 31 : 63;
                u64 op2_trunc = extract_bits(op2, 0, read_size);
                u64 bits_shifted_to_top = extract_bits(m->x, 0, instr.operand - 1) << (read_size - instr.operand + 1);
                op2_trunc >>= instr.operand;
                op2_trunc |= bits_shifted_to_top;
                op2 = op2_trunc;
            }

            logical_exec(prg, instr, op2);
        }
        else {
            // Error...
        }
    } else {
        if (instr.opr == 0b1000) {
            // Multiply
            multiply_exec(prg, instr);
        } else {
            // Error...
        }
    }
}

int get_carry_arith_exec(i64 m, int shift, int shift_size, u8 sf) {
    int carry_result;
    int size = (sf == 0) ? 31 : 63;
    switch (shift) {
        case 0b00: //lsl
            carry_result = extract_bits(m, size - shift_size, size - shift_size);
            break;
        case 0b01: //lsr 
            // intemtional fall-through
        case 0b10: //asr
            carry_result = extract_bits(m, shift_size - 1, shift_size - 1);
        case 0b11:
            // Errors...
            return 0;
    }
    return carry_result;
}

