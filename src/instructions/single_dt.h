#pragma once

#include <stdlib.h>
#include "../defs.h"
#include "../instruction_groups.h"
#include "../emulate.h"

#define ADDR_MODE_POST_INDEX 0x1
#define ADDR_MODE_REG 0x2
#define ADDR_MODE_PRE_INDEX 0x3

void exe_single_dt_instr(Program_State *prg, Single_DT instr);
void load(Single_DT instr, Program_State *prg, int index);
void store(Single_DT instr, Program_State *prg, Register rt, int addr);
