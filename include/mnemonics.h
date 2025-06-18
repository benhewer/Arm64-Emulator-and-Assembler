#ifndef MNEMONICS_H
#define MNEMONICS_H

#include "map.h"
#include "defs.h"
#include "linked_list.h"

// NO_OPCODES is last to reflect the total number of opcodes
typedef enum {
    ADD,    ADDS,   SUB,    SUBS,   CMP,    CMN,    NEG,
    NEGS,   AND,    ANDS,   BIC,    BICS,   EOR,    ORR,
    EON,    ORN,    TST,    MOVK,   MOVN,   MOVZ,   MOV,
    MVN,    MADD,   MSUB,   MUL,    MNEG,   B,      BEQ,
    BR,     STR,    LDR,    LSR,    ASR,    ROR,    LSL,
    BNE,    BGE,    BLT,    BGT,    BLE,    BAL,    NO_OPCODES
} Opcode;


// Function pointer type for instruction parse functions
// Each takes a token list, symbol table and a base address
typedef u32 (*ParseFunc)(Node *, Strmap *, int);

// Builds and returns an array mapping opcodes to their parse functions
ParseFunc *build_parse_map(void);

// uilds and returns a tree mapping instruction strings to `Opcode` values
Strmap *build_instruction_tree(void);

#endif
