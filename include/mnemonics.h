#ifndef MNEMONICS_H
#define MNEMONICS_H

#include "map.h"
#include "defs.h"
#include "linked_list.h"

typedef enum {
    ADD,    ADDS,   SUB,    SUBS,   CMP,    CMN,    NEG,
    NEGS,   AND,    ANDS,   BIC,    BICS,   EOR,    ORR,
    EON,    ORN,    TST,    MOVK,   MOVN,   MOVZ,   MOV,
    MVN,    MADD,   MSUB,   MUL,    MNEG,   B,      BEQ,
    BR,     STR,    LDR,    LSR,    ASR,    ROR,    LSL,
    BNE,    BGE,    BLT,    BGT,    BLE,    BAL,    NO_OPCODES // Should be last to reflect count
} Opcode;

typedef u32 (*ParseFunc)(Node *, Strmap *, int);

ParseFunc *build_parse_map(void);
Strmap *build_instruction_tree(void);

#endif
