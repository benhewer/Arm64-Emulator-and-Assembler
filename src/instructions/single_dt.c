#include "defs.h"
#include "instruction_groups.h"
#include "emulate.h"
#include "utilities.h"
#include "instructions/single_dt.h"

// Loads data from memory into a register, handles 32-bit and 64-bit loads depending on the sf flag
static void load(Single_DT instr, Program_State *prg, int addr) {
    u64 val = fetch_word(prg, addr);

    if (instr.sf) {
        val |= (((u64) fetch_word(prg, addr + WORD_SIZE)) << 32);
    }

    write_reg(prg->registers, instr.rt, val, instr.sf);
}

// Stores data from a register into memory, handles 32-bit and 64-bit stores depending on the sf flag
static void store(Single_DT instr, Program_State *prg, Register rt, int addr) {
    write_word(prg, addr, rt.w);

    if (instr.sf) {
        write_word(prg, addr + WORD_SIZE, rt.x >> 32);
    }
}
 
void exec_single_dt(Program_State *prg, Single_DT instr) {
    int xm;
    Register *xn = &prg->registers[instr.xn];

    i64 addr = read_reg(xn, instr.sf);
    u8 offset_check = extract_bits(instr.offset, 0, 1);

    i16 simm9 = sign_extend(extract_bits(instr.offset, 2, 10), 9, 16);

    switch (offset_check) {
        case ADDR_MODE_POST_INDEX:
            // write-back
            write_reg(prg->registers, instr.xn, addr + simm9, instr.sf);
            break;

        case ADDR_MODE_REG:
            xm = extract_bits(instr.offset, 6, 10);
            addr += read_reg(&prg->registers[xm], instr.sf);
            break;

        case ADDR_MODE_PRE_INDEX:
            // write-back
            write_reg(prg->registers, instr.xn, addr + simm9, instr.sf);
            addr += simm9;
            break;
        default:
            break;
            // Error ..
    }

    // unsigned offset

    if (instr.U) {
        u16 uoffset = instr.offset * (instr.sf ? 8 : 4);
        addr += uoffset;
    } else {
        // Error ...
    }

    instr.L ? load(instr, prg, addr) : store(instr, prg, prg->registers[instr.rt], addr);
}
