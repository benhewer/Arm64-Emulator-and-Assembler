#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../utilities.h"
#include "../map.h"
#include "../linked_list.h"
#include "../instruction_groups.h"
#include "../mnemonics.h"
#include "../token.h"
#include "../defs.h"

u32 parse_dp_reg(Node *tokens, Strmap *map, int unused);
