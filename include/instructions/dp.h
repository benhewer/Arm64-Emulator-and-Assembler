#pragma once

#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include <stdbool.h>

typedef struct {
    u8 sh     : 1;
    u16 imm12 : 12;
    u16 rn    : 5;
} Arithmetic_Op;

// Parses the operand and returns an Arithmetic Operation structure
Arithmetic_Op get_arithmetic_op(i32 operand);

// Calculates the carry-out flag for an arithmetic operation
bool calc_carry(u64 source, u64 operand, u64 result, bool sign, u8 sf);

// Performs a data processing addition or subtraction operation
void dp_add(i64 source, i64 operand, int rd, u8 sf, u8 opc, Program_State *prg);
