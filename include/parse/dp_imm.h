#include "defs.h"
#include "map.h"
#include "linked_list.h"


typedef enum { arithmetic, wide_move } Instr_Type;

u32 parse_dp_imm(Node *tokens, Strmap *map, int unused);
