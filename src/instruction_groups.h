#pragma once

#include "defs.h"

u32 place(i32 n, int start, int end);

typedef struct {
    u8 sf       : 1;
    u8 opc      : 2;
    u8 opi      : 3;
    i32 operand : 18;
    u8 rd       : 5;
} DP_Imm;

typedef struct {
    u8 sf       : 1;
    u8 opc      : 2;
    u8 M        : 1;
    u8 opr      : 4;
    u8 rm       : 5;
    i8 operand  : 6;
    u8 rn       : 5;
    u8 rd       : 5;
} DP_Reg;

typedef struct {
    u8 sf       : 1;
    u8 U        : 1;
    u8 L        : 1;
    i16 offset  : 12;
    u8 xn       : 5;
    u8 rt       : 5;
} Single_DT;

typedef struct {
    u8 sf       : 1;
    i32 simm19  : 19;
    u8 rt       : 5;
} Load_Lit;

typedef struct {
    u8 flag : 2;
    i32 operand : 26;
} Branch;

u32 assemble_branch(Branch instr);
u32 assemble_load_lit(Load_Lit instr);
u32 assemble_single_dt(Single_DT instr);
u32 assemble_dp_reg(DP_Reg instr);
u32 assemble_dp_imm(DP_Imm instr);