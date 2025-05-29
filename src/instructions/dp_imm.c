#include "../instruction_groups.h"
#include "../utilities.h"
#include "../emulate.h"
#include "dp_imm.h"
#include <stdbool.h>
#include <limits.h>

void exe_dp_imm_instr(DP_Imm instr, Program_State *prg) {
    // OPTIONAL TODO: 11111 sometimes encodes stack pointer
    switch (instr.opi) {
        // arithmetic operation
        case 0b010:
            Arithmetic_Op arithmetic_op = get_arithmetic_op(instr.operand);
            exe_arithmetic_instr(instr, arithmetic_op, prg);
            break;
        // wide move
        case 0b101:
            Wide_Move_Op wide_move_op = get_wide_move_op(instr.operand);
            exe_wide_move_instr(instr, wide_move_op, prg);
            break;
        default:
            // invalid instruction
            // TODO: throw error
            break;
    }
}

Wide_Move_Op get_wide_move_op(i32 operand) {
    Wide_Move_Op wide_move_op;
    // operand is 18 bits long
    // hw is bits 17-16
    wide_move_op.hw = extract_bits(operand, 16, 17);
    // imm16 is bits 15-0
    wide_move_op.imm16 = extract_bits(operand, 0, 15);
    return wide_move_op;
}

void exe_arithmetic_instr(DP_Imm instr, Arithmetic_Op op, Program_State *prg) {
    u32 operand = op.imm12;
    if (op.sh == 1) {
        operand <<= 12;
    }

    switch (instr.opc) {
        // add
        case 0b00:
            add(instr, op, operand, false, prg);
            break;
        // adds (add and set flags)
        case 0b01:
            add(instr, op, operand, true, prg);
            break;
        // sub
        case 0b10:
            add(instr, op, -operand, false, prg);
            break;
        // subs (sub and set flags)
        case 0b11:
            add(instr, op, -operand, true, prg);
            break;
        default:
            // should never be reached
            break;
    }
}

void add(DP_Imm instr, Arithmetic_Op op, int operand, bool set_flags, Program_State* prg) {
    bool carry_cond;
    bool signed_OF_UF;

    Register rsrc = prg->registers[op.rn];

    Register *registers = prg->registers;
    u8 sf = instr.sf;

    // rdest <- rsrc + operand
    i64 source = read_reg(&rsrc, sf);
    i64 result = source + operand;
    write_reg(registers, instr.rd, result, sf);
/* 
    if ((i64)operand < 0) {
        // subtraction: op = -B => want src >= B to set C
        u64 B = (sf ? (u64)(-operand) : (u64)(u32)(-operand));
        carry_cond = source >= B;
    } else {
        // addition: C = res overflowed N bits
        carry_cond = result < source;
    } */

    i64 threshold = (sf ? INT64_MAX : INT32_MAX) - source;
    /* i64 neg_threshold = (sf ? INT64_MIN : INT32_MIN) - source; */
    carry_cond = operand > threshold;

    signed_OF_UF = (read_reg(&rsrc, sf) > 0 && operand > 0 && result < 0)
                || (read_reg(&rsrc, sf) < 0 && operand < 0 && result > 0);

    if (set_flags) {
        PSTATE_Reg* pstate = &prg->pstate;

        set_nz_flags(prg, result, sf);
        pstate->carry_cond = carry_cond;
        pstate->overflow_cond = signed_OF_UF;
    }
}

void exe_wide_move_instr(DP_Imm instr, Wide_Move_Op op, Program_State* prg) {
    Register* rdest = &prg->registers[instr.rd];
    i64 operand = ((i64)op.imm16) << (op.hw * 16);
    u64 mask = ~(0xFFFFL << (op.hw * 16));
    u8 sf = instr.sf;

    switch (instr.opc) {
        case 0b00:
            mov(instr, ~operand, sf, prg);
            break;
        case 0b10:
            mov(instr, operand, sf, prg);
            break;
        case 0b11:
            // movk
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