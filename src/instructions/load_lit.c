#include <stdio.h>
#include "../data_types.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"

void load_lit(Program_State* prg, Load_Lit instr) {
    int index = prg->program_counter + instr.simm19 * 4;
    
    int ls_word = fetch_word(prg, index);
    int ms_word = fetch_word(prg, index+4);

    write_reg(
        prg->registers, 
        instr.rt, 
        ls_word << 32 | ms_word, 
        instr.sf
    );
}