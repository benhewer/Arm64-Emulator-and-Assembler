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

void exe_dp_imm_instr(DP_Imm dp_imm, Program_State *pstate) {
    switch (dp_imm->opi) {
        // arithmetic operation
        0b010:
            // TODO: find arithmetic_op
            exe_arithmetic_instr(dp_imm, arithmetic_op, pstate);
            break;
        // wide move
        0b101:
            // TODO: find wide_move_op
            exe_wide_move_instr(dp_imm, wide_move_op, pstate);
            break;
    }
}

void exe_arithmetic_instr(DP_Imm dp_imm, Arithmetic_Op arithmetic_op, Program_State *pstate) {
    u32 immediate = imm12;
    if (arithmetic_op->sh == 1) {
        // immediate left shift 12
    }
    int bit_width = dp_imm->sf == 0 ? 32 : 64
    // rn and rd have bit width of bit_width
}