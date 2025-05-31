#pragma once

#include <stdio.h>
#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"

#define extract_shift(N) (N >> 1) & 3

#define SHIFT_LSL 0x0
#define SHIFT_LSR 0x1
#define SHIFT_ASR 0x2

#define OPC_ADD 0x0
#define OPC_ADDS 0x1
#define OPC_SUB 0x2
#define OPC_SUBS 0x3

#define LOGIC_AND 0x0
#define LOGIC_BIC 0x1
#define LOGIC_ORR 0x2
#define LOGIC_ORN 0x3
#define LOGIC_EOR 0x4
#define LOGIC_EON 0x5
#define LOGIC_ANDS 0x6
#define LOGIC_BICS 0x7

#define OPR_MULTIPLY 0x8

void arith_exec(Program_State *prg, DP_Reg instr, i64 op2);
void logical_exec(Program_State *prg, DP_Reg instr, i64 op2);
void multiply_exec(Program_State *prg, DP_Reg instr);
void exec_dp_reg(Program_State *prg, DP_Reg instr);
void add_reg(DP_Reg instr, i64 source, i64 operand, u8 opc, Program_State *prg);