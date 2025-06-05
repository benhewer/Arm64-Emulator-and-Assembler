#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"
#include "dp_reg.h"
#include "dp.h"
#include <stdbool.h>

static i64 shift_val(int shift, i64 m, i8 operand, int sf) {
    u64 m_trunc = sf == 0 ? (u32) m : (u64) m;
    // when shifting an unsigned value: logical
    // when shifting a signed value: arithmetic
    switch (shift) {
        case SHIFT_LSL:
            return m << operand;
        case SHIFT_LSR:
            return m_trunc >> operand;
        case SHIFT_ASR:
            return m >> operand;
        default:
            break;
    }
    return m;
}

static void arith_exec(Program_State *prg, DP_Reg instr, i64 op2) {
    i64 source = read_reg(&prg->registers[instr.rn], instr.sf);
    dp_add(source, op2, instr.rd, instr.sf, instr.opc, prg);
}

static void logical_exec(Program_State* prg, DP_Reg instr, i64 op2) {
    // acquire value in Rn register
    Register* n = &prg->registers[instr.rn];
    i64 n_val = read_reg(n, instr.sf);

    u64 result;

    // bit concatenates opc to N
    int concat = (instr.opc << 1) | (instr.opr & 1);

    switch (concat) {
        case LOGIC_AND:
            result = n_val & op2;
            break;
        case LOGIC_BIC:
            result = n_val & ~op2;
            break;
        case LOGIC_ORR:
            result = n_val | op2;
            break;
        case LOGIC_ORN:
            result = n_val | ~op2;
            break;
        case LOGIC_EOR:
            result = n_val ^ op2;
            break;
        case LOGIC_EON:
            result = n_val ^ ~op2;
            break;
        case LOGIC_ANDS:
            result = n_val & op2;
            break;
        case LOGIC_BICS:
            result = n_val & ~op2;
            break;                        
    }

    // write the operation result to the rd register
    write_reg(prg->registers, instr.rd, result, instr.sf);

    // check if a flag-setting instruction is being executed
    if (concat == LOGIC_ANDS || concat == LOGIC_BICS) {
        // set PSTAtE flags
        prg->pstate.neg_cond = (result >> (instr.sf ? 63 : 31)) & 1;
        prg->pstate.carry_cond = 0;
        prg->pstate.overflow_cond = 0;
        prg->pstate.zero_cond = result == 0;
    }
}

static void multiply_exec(Program_State* prg, DP_Reg instr) {
    u8 x = instr.operand >> 5;
    u8 ra = extract_bits(instr.operand, 0, 4);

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
            arith_exec(prg, instr, op2);
        }
        else if (!(instr.opr >> 3)) {
            if (shift == 3) {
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
        if (instr.opr == OPR_MULTIPLY) {
            multiply_exec(prg, instr);
        } else {
            // Error...
        }
    }
}
