#pragma once

#include <stdlib.h>
#include "../defs.h"
#include "../instruction_groups.h"
#include "../emulate.h"

void exe_single_dt_instr(Program_State *prg, Single_DT instr);
void load(Single_DT instr, Program_State *prg, int index);
void store(Single_DT instr, Program_State *prg, Register rt, int addr);
