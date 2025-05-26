#include <stdlib.h>
#include "data_types.h"
#include "instruction_groups.h"
#include "../emulate.h"



void exe_single_dt_instr(Single_DT instr, Program_State *prg)
{
    Register* target = &prg->registers[instr.rt];
    
    Regsiter    source = &prg->registers[instr.xn];
    u32 offset = instr.offset;
    i64 load_size = read_reg(target, instr.sf);
    u8 offset_check = (instr.offset << 10) >> 10;
    
    switch(offset_check)
    {
        // post indexed
        case 0b01:
      
        break;

        // register offset
        case 0b10:
        break;

        // pre indexed
        case 0b11:
        break;

        // unsigned offset
        default:
            if(instr.U == 0b1)
            {
                
            }
        break;

    }

    instr.L ? load() : store();


}