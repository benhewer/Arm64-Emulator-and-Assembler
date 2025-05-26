#pragma once

#include "data_types.h"

#define ZERO_REG_ENC 0b11111

i64 read_reg(Register *r, u8 sf);

void write_reg(Register registers[], int r_idx, i64 val, u8 sf);