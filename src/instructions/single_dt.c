#include <stdlib.h>
#include "../data_types.h"
#include "../instruction_groups.h"
#include "../emulate.h"
#include "../utilities.h"
#include "../fde_cycle.h"
#include "single_dt.h"

void exe_single_dt_instr(Program_State *prg, Single_DT instr)
{
    Register *target = &prg->registers[instr.rt];
    Register *base_reg = &prg->registers[instr.xn];

    int load_size = instr.sf ? 64 : 32;
    int I = (instr.offset >> 1) & 1; 


    int target_addr;

    if (offset_check) {
        // Register offset

    }
/* 
    if (instr.U) {
        // Unsigned Immediate Offset
        int uoffset = offset * (instr.sf ? 8 : 4);
        target_addr = prg->registers[instr.xn] + uoffset;
    } else if (I) {
        // Pre-Indexed
        target_addr = prg->registers[instr.xn] + instr.simm19;  
    } else {

    } */
    
    int index = prg->registers[instr.xn]
    u8 offset_check = instr.offset & 0b11;

    switch(offset_check)
    {
        // post indexed
        case 0b01:
            index = instr.xn;
            break;

        // register offset
        case 0b10:
            int xm = extract_bits(instr.offset, 6, 10);
            index += prg->registers[xm];
            break;

        // pre indexed
        case 0b11:
            u16 simm9 = extract_bits(instr.offset, 2, 10);
            index += simm9;
            break;

        // unsigned offset
        default:
            if (instr.U == 0b1) {
                int uoffset = offset * (instr.sf ? 8 : 4);
                index += uoffset;
            } else {
                // Error ...
            }
        break;
    }

    instr.L ? load(instr, prg, index) 
    : store(instr, prg, index);
}

void load(Single_DT instr, Program_State *prg, int index)
{
    int ls_word = fetch_word(prg, index);
    int ms_word = fetch_word(prg, index + 4);

    
    write_reg(
        prg->registers,
        instr.rt,
        ls_word << 32 | ms_word,
        instr.sf
    );
    
}


void store(Single_DT instr, Program_State *prg, int index)
{

    int ls_word = fetch_word(prg, index);
    int ms_word = fetch_word(prg, index + 8);

       write_reg(
        prg->registers,
        instr.rt,
        ls_word<< 32 | ms_word,
        instr.sf
    );
    
 
}