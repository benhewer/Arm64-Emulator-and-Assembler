#ifndef INSTRUCTION_GROUPS_H
#define INSTRUCTION_GROUPS_H

#include "defs.h"

typedef struct {
  u8 sf       : 1;
  u8 opc      : 2;
  u8 opi      : 3;
  i32 operand : 18;
  u8 rd       : 5;
} DP_Imm;

typedef struct {
  u8 sf       : 1;
  u8 opc      : 2;
  u8 M        : 1;
  u8 opr      : 4;
  u8 rm       : 5;
  i8 operand  : 6;
  u8 rn       : 5;
  u8 rd       : 5;
} DP_Reg;

typedef struct {
  u8 sf       : 1;
  u8 U        : 1;
  u8 L        : 1;
  i16 offset  : 12;
  u8 xn       : 5;
  u8 rt       : 5;
} Single_DT;

typedef struct {
  u8 sf       : 1;
  i32 simm19  : 19;
  u8 rt       : 5;
} Load_Lit;

typedef struct {
  u8 flag : 2;
  i32 operand : 26;
} Branch;

// Assembles a branch instruction into a 32-bit binary value
u32 assemble_branch(Branch instr);

// Assembles a load-literal instruction into a 32-bit binary value
u32 assemble_load_lit(Load_Lit instr);

// Assembles a single data transfer instruction into a 32-bit binary value
u32 assemble_single_dt(Single_DT instr);

// Assembles a data processing (register) instruction into a 32-bit binary value
u32 assemble_dp_reg(DP_Reg instr);

// Assembles a data processing (immediate) instruction into a 32-bit binary value
u32 assemble_dp_imm(DP_Imm instr);

#define DP_IMM       4
#define DP_REG       5
#define BRANCHES     5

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
#define SIMM19_END                  23

#define BRANCH_OPERAND_START        0
#define BRANCH_OPERAND_END          25

#define BRANCH_FLAG_START           30
#define BRANCH_FLAG_END             31

#endif
