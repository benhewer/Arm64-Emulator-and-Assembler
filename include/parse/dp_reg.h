#include "defs.h"
#include "map.h"
#include "linked_list.h"

/*
Parses a data processing register instruction and returns its 32-bit machine
code representation
*/

#define LSL_TYPE 0x0
#define LSR_TYPE 0x1
#define ASR_TYPE 0x2
#define ROR_TYPE 0x3
#define NO_SHIFT -1

u32 parse_dp_reg(Node *tokens, Strmap *map, int unused);
