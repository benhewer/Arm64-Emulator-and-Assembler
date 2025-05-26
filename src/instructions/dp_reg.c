#include <stdio.h>
#include "../data_types.h"
#include "../emulate.h"
#include "../instruction_groups.h"

void decode_dp_reg(Program_State* prg, DP_Imm* instr) {
    Register* m = prg->registers[instr.rm];
    Register* n = prg->registers[instr.rn];
    Register* d = prg->registers[instr.rd];

    i64* d_val = instr.sf ? &d.x : &d.w; // 32/64 bit selection


}
