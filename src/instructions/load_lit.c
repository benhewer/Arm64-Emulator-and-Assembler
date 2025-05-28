#include <stdio.h>
#include "../defs.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "../utilities.h"
#include "load_lit.h"

i32 sign_extend_19_2(u16 number) {
    i32 ans = number;

    if (number >> 18) {
        ans |= 0b11111111111110000000000000000000;
    }

    return ans;
}

void load_lit(Program_State* prg, Load_Lit instr) {
    i64 index = (prg->program_counter - WORD_SIZE) + sign_extend_19_2(instr.simm19) * WORD_SIZE;

    i64 ls_word = (i64) fetch_word(prg, index);
    i64 ms_word = fetch_word(prg, index+WORD_SIZE);

    write_reg(
        prg->registers,
        instr.rt,
        ms_word << 32 | ls_word,
        instr.sf
    );
}