#include "instruction_groups.h"
#include "utilities.h"
#include "emulate.h"
#include "instructions/dp_imm.h"
#include "instructions/dp.h"

// performs a mov operation by writing the operand to
// the destination register, and setting the top bits to
// 0 if 32 bit registers are used
static void mov(DP_Imm instr, i64 operand, u8 sf, Program_State* prg) {
    Register* rdest = &prg->registers[instr.rd];
    // rdest <- operand;
    write_reg(prg->registers, instr.rd, operand, sf);
    // if 64-bit

    if (sf == 0) {
        // set upper 32 bits to 0
        write_reg(prg->registers, instr.rd, read_reg(rdest, sf) & 0xFFFFFFFF, 1);
    }
}

// extracts the wide move operand from the DP_Imm operand
static Wide_Move_Op get_wide_move_op(i32 operand) {
    Wide_Move_Op wide_move_op;
    // operand is 18 bits long
    // hw is bits 17-16
    wide_move_op.hw = extract_bits(operand, 16, 17);
    // imm16 is bits 15-0
    wide_move_op.imm16 = extract_bits(operand, 0, 15);
    return wide_move_op;
}

// Emulates execution of arithmetic instruction, 
// and updates program state accordingly by calling dp_add
static void exe_arithmetic_instr(DP_Imm instr, Arithmetic_Op op, Program_State *prg) {
    u64 operand = op.imm12;

    if (op.sh == 1) {
        operand <<= 12;
    }
    

    i64 source = read_reg(&prg->registers[op.rn], instr.sf);
    dp_add(source, operand, instr.rd, instr.sf, instr.opc, prg);
}

// Emulates execution of wide move instruction,
// and updates program state accordingly by calling the mov
// function with parameters depending on the opcode
static void exe_wide_move_instr(DP_Imm instr, Wide_Move_Op op, Program_State* prg) {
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



// Determines the type of DP_Imm instruction, then
// emulates its execution by updating the program state
void exec_dp_imm(DP_Imm instr, Program_State *prg) {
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
