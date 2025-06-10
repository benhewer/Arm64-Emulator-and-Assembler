#pragma once

#include "instruction_groups.h"
#include "defs.h"
#include "utilities.h"
#include "linked_list.h"
#include "map.h"

#define LOAD  1
#define STORE 0

#define P_OFFSET                2
#define POST_OFFSET_FLAG        0x1
#define OFFSET_FLAG             0x7FF
#define PRE_OFFSET_FLAG         0x3
#define PRE_OFFSET_FLAG         0x3
#define REG_OFFSET              6
#define REG_FLAG                0x81A

u32 parse_single_dt(Node* tokens, Strmap *symbol_table, int base_addr);
