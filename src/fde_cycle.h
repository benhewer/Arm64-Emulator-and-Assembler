#pragma once

#include <stdlib.h>
#include "defs.h"
#include "instruction_groups.h"
#include "emulate.h"

// extract_bits : return bits[start..end] (inclusive)
// #define extract_bits(bits, start, end) ((bits >> start) & ((1 << (end - start + 1) - 1))

#define DP_IMM       0b100
#define DP_REG       0b101
#define BRANCHES    0b101

#define OP0_START                   25
#define OP0_END                     28

#define DP_SF_START                 31
#define DP_SF_END                   31
#define OPC_START                   29
#define OPC_END                     30
#define OPI_START                   23
#define OPI_END                     25
#define DP_IMM_OPERAND_START        5
#define DP_IMM_OPERAND_END          22
#define RD_START                    0
#define RD_END                      4

#define M_START                     28
#define M_END                       28
#define OPR_START                   21
#define OPR_END                     24
#define RM_START                    16
#define RM_END                      20
#define DP_REG_OPERAND_START        10
#define DP_REG_OPERAND_END          15
#define RN_START                    5
#define RN_END                      9

#define SDT_SF_START                30
#define SDT_SF_END                  30
#define U_START                     24
#define U_END                       24
#define L_START                     22
#define L_END                       22
#define OFFSET_START                10
#define OFFSET_END                  21
#define XN_START                    RN_START
#define XN_END                      RN_END
#define RT_START                    RD_START
#define RT_END                      RD_END

#define LL_SF_START                 SDT_SF_START
#define LL_SF_END                   SDT_SF_END
#define SIMM19_START                5
#define SIMM19_END                  21

#define BRANCH_OPERAND_START        0
#define BRANCH_OPERAND_END          25

#define BRANCH_FLAG_START           30
#define BRANCH_FLAG_END             31

void decode(u32 instruction, Program_State* program_state);
