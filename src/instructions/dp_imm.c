#include "../instruction_groups.h"
#include "../utilities.h"
#include "../emulate.h"
#include "dp_imm.h"
#include "dp.h"
#include <stdbool.h>
#include <limits.h>


Wide_Move_Op get_wide_move_op(i32 operand) {
    Wide_Move_Op wide_move_op;
    // operand is 18 bits long
    // hw is bits 17-16
    wide_move_op.hw = extract_bits(operand, 16, 17);
    // imm16 is bits 15-0
    wide_move_op.imm16 = extract_bits(operand, 0, 15);
    return wide_move_op;
}

void exe_dp_imm_instr(DP_Imm instr, Program_State *prg) {
    // OPTIONAL TODO: 11111 sometimes encodes stack pointer
    switch (instr.opi) {
        case DP_IMM_ARITHMETIC:
            exe_arithmetic_instr(instr, get_arithmetic_op(instr.operand), prg);
            break;
        case DP_IMM_WIDE_MOVE:
            exe_wide_move_instr(instr, get_wide_move_op(instr.operand), prg);
            break;
        default:
            // invalid instruction
            // TODO: throw error
            break;
    }
}

void exe_arithmetic_instr(DP_Imm instr, Arithmetic_Op op, Program_State *prg) {
    u64 operand = op.imm12;

    if (op.sh == 1) {
        operand <<= 12;
    }

    switch (instr.opc) {
        // add
        case OPC_ADD:
            add(instr, op, operand, false, false, prg);
            break;
        // adds (add and set flags)
        case OPC_ADDS:
            add(instr, op, operand, false, true, prg);
            break;
        // sub
        case OPC_SUB:
            add(instr, op, operand, true, false, prg);
            break;
        // subs (sub and set flags)
        case OPC_SUBS:
            add(instr, op, operand, true, true, prg);
            break;
        default:
            // should never be reached
            break;
    }
}

void add(DP_Imm instr, Arithmetic_Op op, i64 operand, bool sign, bool set_flags, Program_State* prg) {
    Register rsrc = prg->registers[op.rn];
    Register *registers = prg->registers;

    i64 source = read_reg(&rsrc, instr.sf);
    i64 result;

    if (sign) {
        result = source - operand;
    } else {
        result = source + operand;
    }

    i64 s_operand = operand;

    if (sign) {
        s_operand = -s_operand;
    }

    write_reg(registers, instr.rd, result, instr.sf);
    bool carry_cond = calc_carry((u64) source, (u64) operand, (u64) result, sign, instr.sf);
    bool overflow_cond = ((source > 0 && s_operand > 0 && result < 0) ||
                        (source < 0 && s_operand < 0 && result > 0));

    if (set_flags) {
        set_nz_flags(prg, result, instr.sf);
        prg->pstate.carry_cond = carry_cond;
        prg->pstate.overflow_cond = overflow_cond;
    }
}

void exe_wide_move_instr(DP_Imm instr, Wide_Move_Op op, Program_State* prg) {
    Register* rdest = &prg->registers[instr.rd];
    i64 operand = ((i64)op.imm16) << (op.hw * 16);
    u64 mask = ~(0xFFFFL << (op.hw * 16));
    u8 sf = instr.sf;

    switch (instr.opc) {
        case OPC_MOVN:
            mov(instr, ~operand, sf, prg);
            break;
        case OPC_MOVZ:
            mov(instr, operand, sf, prg);
            break;
        case OPC_MOVK:
            mov(instr, ((read_reg(rdest, sf)) & mask) | operand, sf, prg);
            break;
        default:
            // invalid instruction
            // TODO: throw error
            break;
    }
}

void mov(DP_Imm instr, i64 operand, u8 sf, Program_State* prg) {
    Register* rdest = &prg->registers[instr.rd];
    // rdest <- operand;
    write_reg(prg->registers, instr.rd, operand, sf);
    // if 64-bit

    if (sf == 0) {
        // set upper 32 bits to 0
        write_reg(prg->registers, instr.rd, read_reg(rdest, sf) & 0xFFFFFFFF, 1);
    }
}
