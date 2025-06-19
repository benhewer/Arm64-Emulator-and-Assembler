#include "defs.h"
#include "map.h"
#include "linked_list.h"

typedef enum { arithmetic, wide_move } Instr_Type;

#define OPC_ADD     0x0
#define OPC_ADDS    0x1
#define OPC_SUB     0x2
#define OPC_SUBS    0x3
#define OPC_MOVN    0x0
#define OPC_MOVZ    0x2
#define OPC_MOVK    0x3
#define OPC_CMP     OPC_SUBS
#define OPC_CMN     OPC_ADDS
#define OPC_NEG     OPC_SUB
#define OPC_NEGS    OPC_SUBS
/*
Parses a data processing immediate instruction and returns its 32-bit machine
code representation
*/
u32 parse_dp_imm(Node *tokens, Strmap *map, int unused);
