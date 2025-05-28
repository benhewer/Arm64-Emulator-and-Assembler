#include <stdlib.h>
#include "../defs.h"
#include "../instruction_groups.h"
#include "../emulate.h"
#include "../utilities.h"
#include "../fde_cycle.h"
#include "single_dt.h"

void load(Single_DT instr, Program_State *prg, int addr) {
    i64 val = fetch_word(prg, addr);

    if (instr.sf) {
        val |= (((i64) fetch_word(prg, addr + 4)) << 32);
    }

    write_reg(prg->registers, instr.rt, val, instr.sf);
}

void store(Single_DT instr, Program_State *prg, Register rt, int addr) {
    write_word(prg, addr, rt.w);

    if (instr.sf) {
        write_word(prg, addr + 4, rt.x >> 32);
    }
}

void exe_single_dt_instr(Program_State* prg, Single_DT instr)
{
    /* Register *target = &prg->registers[instr.rt];
    Register *base_reg = &prg->registers[instr.xn]; */

    int addr = read_reg(&prg->registers[instr.xn], instr.sf);
    u8 offset_check = instr.offset & 0b11;

    switch(offset_check)
    {
        // post indexed
        case 0b01:
            addr += instr.xn;
            break;

        // register offset
        case 0b10:
            int xm = extract_bits(instr.offset, 6, 10);
            addr += read_reg(&prg->registers[xm], instr.sf);
            break;

        // pre indexed
        case 0b11:
            u16 simm9 = extract_bits(instr.offset, 2, 10);
            addr += simm9;
            break;

        // unsigned offset
        default:
            if (instr.U == 0b1) {
                int uoffset = instr.offset * (instr.sf ? 8 : 4);
                addr += uoffset;
            } else {
                // Error ...
            }
           break;
    }

    instr.L ? load(instr, prg, addr) : store(instr, prg, prg->registers[instr.rt], addr);
}