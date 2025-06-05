#pragma once

#include <stdlib.h>
#include "../instruction_groups.h"
#include "../defs.h"
#include "../utilities.h"
#include "../linked_list.h"

#define LOAD  1
#define STORE 0


void check_addrmode(Node* tokens, Single_DT *instr, Node* check);

u8 extract_reg(char *reg);

Single_DT parse_singledt(Node* tokens, Strmap *symbol_table, int base_addr);