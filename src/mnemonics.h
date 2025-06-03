#pragma once

#define ADD     0
#define ADDS    1
#define SUB     2
#define SUBS    3
#define CMP     4
#define CMN     5
#define NEG     6
#define NEGS    7
#define AND     8
#define ANDS    9
#define BIC     10
#define BICS    11
#define EOR     12
#define ORR     13
#define EON     14
#define ORN     15
#define TST     16
#define MOVK    17
#define MOVN    18
#define MOVZ    19
#define MOV     20
#define MVN     21
#define MADD    22
#define MSUB    23
#define MUL     24
#define MNEG    25
#define B       26
#define BCOND   27
#define BR      28
#define STR     29
#define LDR     30

Strmap *build_instruction_tree();