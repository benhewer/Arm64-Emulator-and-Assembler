#pragma once

#include <stdlib.h>
#include "../instruction_groups.h"
#include "../defs.h"
#include "../utilities.h"


void decode_branch(Program_State* prg, Branch branch);

void cond_branch(u8 cond, i64 offset, Program_State* prg);