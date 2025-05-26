#pragma once

#include "data_types.h"
#include "emulate.h"

#define ZERO_REG_ENC 0b11111

i64 read_reg(Register *r, u8 sf) {
    // i64 is fine cus if we return r.w, the upper 4 bytes are zero
    return sf ? r->x : r->w;
}

void write_reg(Register registers[], int r_idx, i64 val, u8 sf) {
    /*
      when writing to the lower 32 bits of the register
      r.w is set to the lower 32 bits of val (the upper 32 bits are 0)
    */

    if (r_idx == ZERO_REG_ENC) {
        return;
    }

    Register *r = &registers[r_idx];

    if (sf) {
        r->x = val;
    } else {
        r->w = val;
    }
}