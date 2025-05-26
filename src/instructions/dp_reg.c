#include <stdio.h>
#include "../data_types.h"
#include "../emulate.h"
#include "../instruction_groups.h"

#define extract_shift(N) (N >> 1) & 0b11 

void decode_dp_reg(Program_State* prg, DP_Imm* instr) {
    Register* m = prg->registers[instr.rm];
    Register* n = prg->registers[instr.rn];
    Register* d = prg->registers[instr.rd];

    i64* d_val = instr.sf ? &d.x : &d.w; // 32/64 bit selection

    if (!M) {
        int shift = extract_shift(instr.opr);
        if (!(instr.opr & 1) & (opr >> 3)) {
            // Arith
        }
        else if !(opr >> 3) {
            // Bit-Logic
        }
        else {
            // Error...
        }
    } else {
        if (opr == 0b1000) {
            // Multiply
        } else {
            // Error... 
        }
    }
}

void arith_exec(Program_State* prg, int shift, Register* m) {
    // when shifting an unsigned value: logical
    // when shifting a signed value: arithmetic
    switch (shift) {
        case 0b00: // lsl
            *m <<= shift;
            break;
        case 0b01: // lsr
            *m = ((unsigned int) *m) >> shift 
            break;
        case 0b10:
            *m >>= shift;
            break;
        default:
            // Error...
    }
}