#pragma once

#include "../instruction_groups.h"
#include "../utilities.h"
#include "../emulate.h"
#include "dp.h"
#include <stdbool.h>

#define DP_IMM_ARITHMETIC 0x2
#define DP_IMM_WIDE_MOVE 0x5

#define OPC_ADD 0x0
#define OPC_ADDS 0x1
#define OPC_SUB 0x2
#define OPC_SUBS 0x3

#define OPC_MOVN 0x0
#define OPC_MOVZ 0x2
#define OPC_MOVK 0x3

void exe_dp_imm_instr(DP_Imm instr, Program_State *prg);

typedef struct {
    u8 hw     : 2;
    u16 imm16 : 16;
} Wide_Move_Op;

Wide_Move_Op get_wide_move_op(i32 operand);

void exe_arithmetic_instr(DP_Imm instr, Arithmetic_Op op, Program_State *prg);
void add(DP_Imm instr, Arithmetic_Op op, i64 operand, bool sign, bool set_flags, Program_State* prg);

void exe_wide_move_instr(DP_Imm instr, Wide_Move_Op op, Program_State* prg);
void mov(DP_Imm instr, i64 operand, u8 sf, Program_State* prg);
