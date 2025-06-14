#pragma once

typedef enum {
    ADD,    ADDS,   SUB,    SUBS,   CMP,    CMN,    NEG,
    NEGS,   AND,    ANDS,   BIC,    BICS,   EOR,    ORR,
    EON,    ORN,    TST,    MOVK,   MOVN,   MOVZ,   MOV,
    MVN,    MADD,   MSUB,   MUL,    MNEG,   B,      BEQ,
    BR,     STR,    LDR,    LSR,    ASR,    ROR,    LSL,
    BNE,    BGE,    BLT,    BGT,    BLE,    BAL,    NO_OPCODES // Should be last to reflect count
} Opcode;
