#include <stdio.h>
#include "../data_types.h"
#include "../emulate.h"
#include "../instruction_groups.h"

#define extract_shift(N) (N >> 1) & 0b11 

i64 read_reg(Register *r, u8 sf) {
    // i64 is fine cus if we return r.w, the upper 4 bytes are zero
    return sf ? r->x : r->w; 
}

void write_reg(Register* r, i64 val, u8 sf) {
    /* 
      when writing to the lower 32 bits of the register
      r.w is set to the lower 32 bits of val (the upper 32 bits are 0)
    */
    
    if (sf) {
        r->x = val;
    } else {
        r->w = val;
    }
}

i64 arith_exec(int shift, i64 m, i8 operand) {
    // when shifting an unsigned value: logical
    // when shifting a signed value: arithmetic
    switch (shift) {
        case 0b00: // lsl
            return m << operand;
        case 0b01: // lsr
            return ((unsigned int) m) >> operand;
        case 0b10: // asr
            return m >> operand;
        default:
            // Error...
    }
    // todo condition flags
}


void logical_exec(Program_State* prg, DP_Reg instr, int shift) {
    Register* d = &prg->registers[instr.rd];
    Register* n = &prg->registers[instr.rn];
    Register* m = &prg->registers[instr.rm];

    i64 m_val = instr.sf ? m->x : m->w;

    int op2 = arith_exec(shift, m_val, instr.operand);

    i64 n_val = read_reg(n, instr.sf);
    i64 result;

    int concat = (instr.opc << 1) | (instr.opr & 1); // concat opc to N

    switch (concat) { 
        case 0b000:
            result = n_val & op2;
            break;
        case 0b001:
            result = n_val & ~op2;
            break;
        case 0b010:
            result = n_val | op2;
            break;
        case 0b011:
            result = n_val | ~op2;
            break;
        case 0b100:
            result = n_val ^ op2;
            break;
        case 0b101:
            result = n_val ^ ~op2;
            break;
        case 0b110:
            result = n_val & op2;
            break;
        case 0b111:
            result = n_val & ~op2;
            break;
        default:
            // Error...
    }

    write_reg(d, result, instr.sf);

    if (concat == 0b110 || concat == 0b111) {
        prg->pstate.neg_cond = (result >> (instr.sf ? 63 : 31)) & 1;
        prg->pstate.carry_cond = 0;
        prg->pstate.overflow_cond = 0;
        prg->pstate.zero_cond = result == 0;
    }
}

void decode_dp_reg(Program_State* prg, DP_Reg instr) {
    Register* m = &prg->registers[instr.rm];
    Register* d = &prg->registers[instr.rd];

    if (!(instr.M)) {
        int shift = extract_shift(instr.opr);
        if (!(instr.opr & 1) && (instr.opr >> 3)) {
            // TODO: Condition code updates for arith.
            write_reg(
                d,
                arith_exec(shift, read_reg(m, instr.sf), instr.operand),
                instr.sf
            );
        }
        else if (!(instr.opr >> 3)) {
            logical_exec(prg, instr, shift);
        }
        else {
            // Error...
        }
    } else {
        if (instr.opr == 0b1000) {
            // Multiply
        } else {
            // Error... 
        }
    }
}
