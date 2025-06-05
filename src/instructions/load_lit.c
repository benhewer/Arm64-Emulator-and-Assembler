#include <stdio.h>
#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"
#include "load_lit.h"

void load_lit(Program_State* prg, Load_Lit instr) {

    // Subtracted 4 from PC as the PC was already incremented in emulate.c
    // index = PC(old) + 4*simm19
    i64 index = (prg->program_counter - WORD_SIZE) + instr.simm19 * WORD_SIZE;

    // signed word is fetched 
    i64 ls_word = (i64) fetch_word(prg, index);
    i64 ms_word = fetch_word(prg, index + WORD_SIZE);

    // depending on sf writes 64 bits or the right 32 bits 
    write_reg(
        prg->registers,
        instr.rt,
        ms_word << 32 | ls_word,
        instr.sf
    );
}
