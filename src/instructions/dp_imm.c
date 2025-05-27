#include "../instruction_groups.h"
#include "../utilities.h"
#include "../emulate.h"
#include <stdbool.h>

typedef struct {
    u8 sh     : 1;
    u16 imm12 : 12;
    u16 rn    : 5;
} Arithmetic_Op;

typedef struct {
    u8 hw     : 2;
    u16 imm16 : 16;
} Wide_Move_Op;

void exe_dp_imm_instr(DP_Imm instr, Program_State *prg);

Arithmetic_Op get_arithmetic_op(i32 operand);
Wide_Move_Op get_wide_move_op(i32 operand);

void exe_arithmetic_instr(DP_Imm instr, Arithmetic_Op op, Program_State *prg);
void add(DP_Imm instr, Arithmetic_Op op, int operand, bool set_flags, Program_State* prg);

void exe_wide_move_instr(DP_Imm instr, Wide_Move_Op op, Program_State* prg);
void mov(DP_Imm instr, i64 operand, u8 sf, Program_State* prg);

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

Arithmetic_Op get_arithmetic_op(i32 operand) {
    Arithmetic_Op arithmetic_op;
    // operand is 18 bits long
    // sh is bit 17
    arithmetic_op.sh = operand >> 17;
    // imm12 is bits 16-5
    arithmetic_op.imm12 = (operand << 1) >> 6;
    // rn is bits 4-0
    arithmetic_op.rn = operand & 0b11111;
    return arithmetic_op;
}

Wide_Move_Op get_wide_move_op(i32 operand) {
    Wide_Move_Op wide_move_op;
    // operand is 18 bits long
    // hw is bits 17-16
    wide_move_op.hw = operand >> 16;
    // imm16 is bits 15-0
    wide_move_op.imm16 = operand & 0xFFFF;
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

    Register* rdest = &prg->registers[instr.rd];
    Register rsrc = prg->registers[op.rn];

    Register *registers = prg->registers;
    u8 sf = instr.sf;

    // rdest <- rsrc + operand
    int source = read_reg(&rsrc, sf);
    write_reg(registers, instr.rd, source + operand, sf);

    // if adding, and output < input1
    carry_cond = (operand > 0 && read_reg(rdest, sf) < read_reg(&rsrc, sf)) 
    // or if subbing, and output > input1
                || (operand < 0 && read_reg(rdest, sf) > read_reg(&rsrc, sf));

    signed_OF_UF = (read_reg(&rsrc, sf) > 0 && operand > 0 && read_reg(rdest, sf) < 0)
                || (read_reg(&rsrc, sf) < 0 && operand < 0 && read_reg(rdest, sf) > 0);

    if (set_flags) {
        PSTATE_Reg* pstate = &prg->pstate;

        pstate->neg_cond = read_reg(rdest, sf) < 0 ? 1 : 0;
        pstate->zero_cond = read_reg(rdest, sf) == 0;
        pstate->carry_cond = carry_cond;
        pstate->overflow_cond = signed_OF_UF;
    }
}

void exe_wide_move_instr(DP_Imm instr, Wide_Move_Op op, Program_State* prg) {
    Register* rdest = &prg->registers[instr.rd];
    i64 operand = ((i64)op.imm16) << (op.hw * 16);
    u64 mask = ~(0xFFFF << (op.hw * 16));
    u8 sf = instr.sf;

    switch (instr.opc) {
        case 0b00:
            mov(instr, ~operand, sf, prg);
            break;
        case 0b10:
            mov(instr, operand, sf, prg);
            break;
        case 0b11:
            mov(instr, (read_reg(rdest, sf) & mask) | operand, sf, prg);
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
        write_reg(prg->registers, instr.rd, read_reg(rdest, sf) & 0xFFFFFFFF, sf);
    }
}