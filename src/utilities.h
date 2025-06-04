#pragma once

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "defs.h"
#include "emulate.h"

#define str_eq(a, b) strcmp(a, b) == 0

// sign extend a x-bit value to a y-bit value
#define sign_extend_mask(X, Y) (((1UL << (Y - X)) - 1) << X)
#define sign_extend(N, X, Y)    N | ((N >> (X - 1)) & 1 ? sign_extend_mask(X, Y) : 0)
// allocated heap memory for a struct
#define NEW(s) malloc(sizeof(struct s))

i64 read_reg(Register *r, u8 sf);
void write_reg(Register registers[], int r_idx, i64 val, u8 sf);

void printerr(char *err_msg);
u32 fetch_word(Program_State *prg, int addr);
void write_word(Program_State *prg, int addr, u32 value);
void printState(Program_State *program_state, FILE *output_stream);
u64 extract_bits(u64 bits, int start, int end);
void set_nz_flags(Program_State *prg, i64 result, u8 sf);
u32 place(i32 n, int start, int end);