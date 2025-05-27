#include <stdio.h>
#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"
#include "load_lit.h"

void load_lit(Program_State* prg, Load_Lit instr) {
    int index = prg->program_counter + instr.simm19 * WORD_SIZE;
    
    i64 ls_word = (i64) fetch_word(prg, index);
    int ms_word = fetch_word(prg, index+WORD_SIZE);

    write_reg(
        prg->registers, 
        instr.rt, 
        ls_word << 32 | ms_word, 
        instr.sf
    );
}