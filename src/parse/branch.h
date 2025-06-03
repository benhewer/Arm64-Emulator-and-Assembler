#pragma once

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include "../defs.h"
#include "../token.h"
#include "../map.h"
#include "../instruction_groups.h"
#include "../fde_cycle.h"
#include "../instructions/branch.h"

#define str_eq(a, b) strcmp(a, b) == 0

u32 parse_literal(Token token, Strmap *symbol_table);
u32 parse_branch(Token *tokens, Strmap *symbol_table, int base_addr);
