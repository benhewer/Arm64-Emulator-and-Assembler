#pragma once

#include <stdio.h>
#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"

#define extract_shift(N) (N >> 1) & 0b11

i64 arith_exec(int shift, i64 m, i8 operand);
void logical_exec(Program_State* prg, DP_Reg instr, int shift);
void multiply_exec(Program_State* prg, DP_Reg instr);
void decode_dp_reg(Program_State* prg, DP_Reg instr);
void set_carry_dp_reg(Program_State* prg, DP_Reg instr, int shift_size);