#pragma once

#include <stdio.h>
#include "data_types.h"
#include "emulate.h"

#define ZERO_REG_ENC 0b11111

i64 read_reg(Register *r, u8 sf);
void write_reg(Register registers[], int r_idx, i64 val, u8 sf);

void printerr(char *err_msg);
u32 fetch_word(Program_State *prg, int addr);
void printState(Program_State *program_state, FILE *output_stream);