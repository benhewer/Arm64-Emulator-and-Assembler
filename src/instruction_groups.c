#include "instruction_groups.h"
#include "defs.h"
#include "utilities.h"

// Assembles a branch instruction into a 32-bit binary value
u32 assemble_branch(Branch instr) {
    return place(instr.flag, BRANCH_FLAG_START, BRANCH_FLAG_END)
         | place(0x5, 26, 29)
         | place(instr.operand, 0, 26);
}

// Assembles a load-literal instruction into a 32-bit binary value
u32 assemble_load_lit(Load_Lit instr) {
    return place(0, 31, 31)
         | place(instr.sf, LL_SF_START, LL_SF_END)
         | place(0x18ULL, 24, 29)
         | place(extract_bits(instr.simm19, 0, 19), SIMM19_START, SIMM19_END)
         | place(instr.rt, RT_START, RT_END);
}

// Assembles a single data transfer instruction into a 32-bit binary value
u32 assemble_single_dt(Single_DT instr) {
    return place(1, 31, 31)
         | place(instr.sf, SDT_SF_START, SDT_SF_END)
         | place(0x1C, 25, 29)
         | place(instr.U, U_START, U_END)
         | place(0, 23, 23)
         | place(instr.L, L_START, L_END)
         | place(instr.offset, OFFSET_START, OFFSET_END)
         | place(instr.xn, XN_START, XN_END)
         | place(instr.rt, RT_START, RT_END);
}

// Assembles a data processing (register) instruction into a 32-bit binary value
u32 assemble_dp_reg(DP_Reg instr) {
    return place(instr.sf, DP_SF_START, DP_SF_END)
         | place(instr.opc, OPC_START, OPC_END)
         | place(instr.M, M_START, M_END)
         | place(0x5, 25, 27)
         | place(instr.opr, OPR_START, OPR_END)
         | place(instr.rm, RM_START, RM_END)
         | place(instr.operand, DP_REG_OPERAND_START, DP_REG_OPERAND_END)
         | place(instr.rn, RN_START, RN_END)
         | place(instr.rd, RD_START, RD_END);
}

// Assembles a data processing (immediate) instruction into a 32-bit binary value
u32 assemble_dp_imm(DP_Imm instr) {
    return place(instr.sf, DP_SF_START, DP_SF_END)
         | place(instr.opc, OPC_START, OPC_END)
         | place(0x4, 26, 28)
         | place(instr.opi, OPI_START, OPI_END)
         | place(instr.operand, DP_IMM_OPERAND_START, DP_IMM_OPERAND_END)
         | place(instr.rd, RD_START, RD_END);
}