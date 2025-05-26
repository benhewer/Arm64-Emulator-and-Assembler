#pragma once

#include <stdlib.h>
#include "data_types.h"
#include "instruction_groups.h"
#include "emulate.h"

void decode(u32 instruction, Program_State* program_state);
