#pragma once

#include <stdio.h>
#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"

#define extract_shift(N) (N >> 1) & 0b11

void arith_exec(Program_State *prg, DP_Reg instr, int op2);
void logical_exec(Program_State* prg, DP_Reg instr, int shift);
void multiply_exec(Program_State* prg, DP_Reg instr);
void exec_dp_reg(Program_State* prg, DP_Reg instr);
int get_carry_arith_exec(i64 m, int shift, int shift_size, u8 sf);