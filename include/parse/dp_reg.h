#include "defs.h"
#include "map.h"
#include "linked_list.h"

/*
Parses a data processing register instruction and returns its 32-bit machine
code representation
*/
u32 parse_dp_reg(Node *tokens, Strmap *map, int unused);
