#include <stdlib.h>
#include "data_types.h"
#include "instruction_groups.h"
#include "../emulate.h"



void exe_single_dt_instr(Single_DT instr, Program_State *prg)
{
    Register* target = &prg->registers[instr.rt];
    Regsiter source = &prg->registers[instr.xn];
    u32 offset = instr.offset;
    i64 load_size = read_reg(target, instr.sf);
    u8 offset_check = (instr.offset << 10) >> 10;
    
    int index;
    switch(offset_check)
    {
        // post indexed
        case 0b01:
        index = instr.xn;
        break;

        // register offset
        case 0b10:
        int xm = (instr.offset << 1) >> 7;
        index = instr.xn + xm;
        break;

        // pre indexed
        case 0b11:
        index = instr.xn + (instr.offset << 1) >> 3;
        break;

        // unsigned offset
        default:
            if(instr.U == 0b1)
            {
             
                int uoffset;
                // 32 bit target register
                if(instr.sf == 0b0)
                {
                    uoffset = offset *4;
                }

                // 64 bit target register
                else if(instr.sf == 0b1)
                {
                 
                    uoffset = offset * 8;
                }
                index = instr.xn + uoffset;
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
        ls_word<< 32 | ms_word,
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