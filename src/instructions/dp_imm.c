#include "instruction_groups.h"

struct Arithmetic_Op {
    u8 sh     : 1;
    u16 imm12 : 12;
    u16 rn    : 5;
}

struct Wide_Move_Op {
    u8 bw     : 2;
    u16 imm16 : 16;
}

void exe_dp_imm_instr(DP_Imm instr, Program_State *prg) {
    switch (instr.opi) {
        // arithmetic operation
        0b010:
            // TODO: find arithmetic_op
            exe_arithmetic_instr(instr, arithmetic_op, prg);
            break;
        // wide move
        0b101:
            // TODO: find wide_move_op
            exe_wide_move_instr(instr, wide_move_op, prg);
            break;
        default:
            // invalid instruction
            // TODO: throw error
            break;
    }
}

void exe_arithmetic_instr(DP_Imm instr, Arithmetic_Op op, Program_State *prg) {
    Register* rdest = prg->registers[instr.rd];
    Register* rsrc = prg->registers[instr.rn];

    int operand = op->imm12;
    if (op->sh == 1) {
        operand <<= 12;
    }
    int bit_width = instr->sf == 0 ? 32 : 64

    switch (instr.opc) {
        // add
        case 0b00:
            add(rd, rn, operand, bit_width, set_flags=false);
            break;
        // adds (add and set flags)
        case 0b01:
            add(rd, rn, operand, bit_width, set_flags=true)
            break;
        // sub
        case 0b10:
            add(rd, rn, -operand, bit_width, set_flags=false)
            break;
        // subs (sub and set flags)
        case 0b11:
            add(rd, rn, -operand, bit_width, set_flags=true)
            break;
    }

    void add(Register* rdest, Register* rsrc, int operand, int bit_width, bool set_flags) {
        // TODO: set flags
        if (bit_width == 32) {
            rdest->w = rsrc->w + operand;
        } else if (bit_width == 64) {
            rdest->x = rsrc->x + operand;
        } else {
            // TODO: throw error
        }
    }
}

void exe_wide_move_instr(DP_Imm instr, Wide_Move_Op op, Program_State* prg) {
    Register* rdest = prg->registers[instr.rd];
    int operand = op.imm16 << (op.hw * 16)
    int bit_width = instr->sf == 0 ? 32 : 64

    switch (instr.opc) {
        case 0b00:
            mov();
            break;
        case 0b10:
            mov();
            break;
        case 0b11:
            mov();
            break;
        default:
            // invalid instruction
            // TODO: throw error
            break;
    }

    void mov(Register* rdest, int operand, int bit_width) {
        if (bit_width == 32) {
            rdest  = 
        }
    }
}