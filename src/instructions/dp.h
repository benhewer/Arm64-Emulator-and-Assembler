#pragma once

#include <stdio.h>
#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"
#include "dp.h"
#include <stdbool.h>

#define OPC_ADD 0x0
#define OPC_ADDS 0x1
#define OPC_SUB 0x2
#define OPC_SUBS 0x3

typedef struct {
    u8 sh     : 1;
    u16 imm12 : 12;
    u16 rn    : 5;
} Arithmetic_Op;

Arithmetic_Op get_arithmetic_op(i32 operand);
bool calc_carry(u64 source, u64 operand, u64 result, bool sign, u8 sf);
void dp_add(i64 source, i64 operand, int rd, u8 sf, u8 opc, Program_State *prg);
