#pragma once

#include <stdio.h>
#include "defs.h"
#include "emulate.h"

i64 read_reg(Register *r, u8 sf);
void write_reg(Register registers[], int r_idx, i64 val, u8 sf);

void printerr(char *err_msg);
u32 fetch_word(Program_State *prg, int addr);
void write_word(Program_State *prg, int addr, u32 value);
void printState(Program_State *program_state, FILE *output_stream);
u64 extract_bits(u64 bits, int start, int end);
void set_nz_flags(Program_State *prg, Register *result, u8 sf);