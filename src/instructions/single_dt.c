#include <stdlib.h>
#include "../data_types.h"
#include "../instruction_groups.h"
#include "../emulate.h"
#include "../utilities.h"
#include "../fde_cycle.h"
#include "single_dt.h"

void exe_single_dt_instr(Program_State* prg, Single_DT instr)
{
    Register *target = &prg->registers[instr.rt];
    Register *base_reg = &prg->registers[instr.xn];

    int load_size = instr.sf ? 64 : 32;
    int I = (instr.offset >> 1) & 1; 


    int target_addr;
    int addr = read_reg(&prg->registers[instr.xn], instr.sf);
    u8 offset_check = instr.offset & 0b11;

    switch(offset_check)
    {
        // post indexed
        case 0b01:
        addr = instr.xn;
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

    instr.L ? load(instr, prg, addr) : store(instr, prg, addr);
}

void load(Single_DT instr, Program_State *prg, int addr)
{
    int val = fetch_word(prg, addr)

    if (instr.sf) {
        val |= fetch_word(prg, addr + 4) << 32;
    }

    write_reg(prg->registers, instr.rt, val, instr.sf);
}

void store(Single_DT instr, Program_State *prg, int index)
{

    int val = fetch_word(prg, addr)

    if (instr.sf) {
        val |= fetch_word(prg, addr + 4) << 32;
    }

    write_reg(
        prg->registers,
        instr.rt,
        ls_word<< 32 | ms_word,
        instr.sf
    );
}
