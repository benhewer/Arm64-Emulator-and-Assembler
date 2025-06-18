#include "defs.h"
#include "map.h"
#include "linked_list.h"

typedef enum { arithmetic, wide_move } Instr_Type;

/*
Parses a data processing immediate instruction and returns its 32-bit machine
code representation
*/
u32 parse_dp_imm(Node *tokens, Strmap *map, int unused);
