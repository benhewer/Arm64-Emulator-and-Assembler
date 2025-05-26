#include <stdio.h>
#include "../data_types.h"
#include "../emulate.h"
#include "../instruction_groups.h"
#include "utilities.h"

void load_lit(Program_State* prg, Load_Lit instr) {
    int index = prg->program_counter + instr.simm19 * 4;
    int ls_word = (prg->memory)[index]
}