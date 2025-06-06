#include "defs.h"
#include "emulate.h"
#include "instruction_groups.h"
#include "utilities.h"
#include "instructions/dp_reg.h"
#include "instructions/dp.h"

// Performs the shift operation on a value m based on the specified shift type and operand
static i64 shift_val(int shift, i64 m, i8 operand, int sf) {
    // safely truncates m if read mode is 32 bit, prevents an LSR sign-extending negative number
    u64 m_trunc = sf == 0 ? (u32) m : (u64) m;
    // when shifting an unsigned value: logical
    // when shifting a signed value: arithmetic
    switch (shift) {
        case SHIFT_LSL:
            return m << operand;
        case SHIFT_LSR:
            return m_trunc >> operand;
        case SHIFT_ASR:
            return m >> operand;
    }
    // ignores the ROR (0b11) case, as this is only valid for logical instructions
    return m;
}

// Executes addition on two operands: one from a register (Rn) and op2, which is computed via the shift operation
static void arith_exec(Program_State *prg, DP_Reg instr, i64 op2) {
    // get the n-value for aritmetic execution
    i64 source = read_reg(&prg->registers[instr.rn], instr.sf);
    dp_add(source, op2, instr.rd, instr.sf, instr.opc, prg);
}

// Handles logical operations (AND, OR, XOR, etc.) based on the opcode and operand values
static void logical_exec(Program_State* prg, DP_Reg instr, i64 op2) {
    // acquire value in Rn register
    Register* n = &prg->registers[instr.rn];
    i64 n_val = read_reg(n, instr.sf);
    // bit concatenates opc to N
    int concat = (instr.opc << 1) | (instr.opr & 1);

    u64 result;
    switch (concat) {
        case LOGIC_AND:
            result = n_val & op2;
            break;
        case LOGIC_BIC:
            result = n_val & ~op2;
            break;
        case LOGIC_ORR:
            result = n_val | op2;
            break;
        case LOGIC_ORN:
            result = n_val | ~op2;
            break;
        case LOGIC_EOR:
            result = n_val ^ op2;
            break;
        case LOGIC_EON:
            result = n_val ^ ~op2;
            break;
        case LOGIC_ANDS:
            result = n_val & op2;
            break;
        case LOGIC_BICS:
            result = n_val & ~op2;
            break;                        
    }

    // write the operation result to the rd register
    write_reg(prg->registers, instr.rd, result, instr.sf);

    // check if a flag-setting instruction is being executed
    if (concat == LOGIC_ANDS || concat == LOGIC_BICS) {
        // set PSTAtE flags
        prg->pstate.neg_cond = (result >> (instr.sf ? 63 : 31)) & 1;
        prg->pstate.carry_cond = 0;
        prg->pstate.overflow_cond = 0;
        prg->pstate.zero_cond = result == 0;
    }
}

// Executes a multiply operation between two registers
static void multiply_exec(Program_State* prg, DP_Reg instr) {
    // extract value of x-bit
    u8 x = instr.operand >> 5;
    // extract index of the Ra register
    u8 ra = extract_bits(instr.operand, 0, 4);

    // calculate the product of Rn * Rm
    i64 product = read_reg(&prg->registers[instr.rn], instr.sf) * read_reg(&prg->registers[instr.rm], instr.sf);

    // if this is an mneg instr, make the product negative
    if (x) {
        product *= -1;
    }

    // write the result to Rd
    write_reg(
        prg->registers,
        instr.rd,
        read_reg(&prg->registers[ra], instr.sf) + product,
        instr.sf
    );
}


void exec_dp_reg(Program_State* prg, DP_Reg instr) {
    Register* m = &prg->registers[instr.rm];

    // get the code for the shift type
    int shift = extract_shift(instr.opr);
    // calculate the value of Op2
    u64 op2 = shift_val(shift, read_reg(m, instr.sf), instr.operand, instr.sf);

    // decode execution into the arithmetic, logical and multiplication type instructions
    if (!(instr.M)) {
        // when not a multipy 
        if (!(instr.opr & 1) && (instr.opr >> 3)) {
            // match on the code for arithmetic instructions
            arith_exec(prg, instr, op2);
        }
        else if (!(instr.opr >> 3)) {
            // match on the code for logical instructions
            if (shift == SHIFT_ROR) {
                // do ror, as shift_val will not handle ror
                int read_size = (instr.sf == 0) ? 31 : 63;
                u64 op2_trunc = extract_bits(op2, 0, read_size);
                u64 bits_shifted_to_top = extract_bits(m->x, 0, instr.operand - 1) << (read_size - instr.operand + 1);
                op2_trunc >>= instr.operand;
                op2_trunc |= bits_shifted_to_top;
                op2 = op2_trunc;
            }

            logical_exec(prg, instr, op2);
        }
        else {
            // Error...
            // Invalid opr code, instruction type does not exist 
        }
    } else {
        if (instr.opr == OPR_MULTIPLY) {
            // the instruction is a multiple-type instruction
            multiply_exec(prg, instr);
        } else {
            // Invalid opr code, instruction type does not exist 
            // Error...
        }
    }
}
