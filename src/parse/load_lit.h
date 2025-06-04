#pragma once

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../defs.h"
#include "../token.h"
#include "../map.h"
#include "../instruction_groups.h"
#include "../fde_cycle.h"
#include "../instructions/load_lit.h"
#include "../linked_list.h"

#define str_eq(a, b) strcmp(a, b) == 0

u32 parse_load_lit(Node *tokens, Strmap *symbol_table, int base_addr);
