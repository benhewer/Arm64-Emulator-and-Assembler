#pragma once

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