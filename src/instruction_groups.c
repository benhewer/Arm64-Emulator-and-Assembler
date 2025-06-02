#include "instruction_groups.h"
#include "instructions/branch.h"
#include "defs.h"
#include "fde_cycle.h"

u32 place(i32 n, int start, int end) {
    printf("place(n = %d, start = %d, end = %d)\n", n, start, end);
    return extract_bits(n << start, 0, end);
}

u32 assemble_branch(Branch instr) {
    return place(instr.flag, BRANCH_FLAG_START, BRANCH_FLAG_END)
         | place(0x5, 26, 29)
         | place(instr.operand, 0, 26);
}

u32 assemble_load_lit(Load_Lit instr) {
    return place(0, 31, 31)
         | place(instr.sf, LL_SF_START, LL_SF_END)
         | place(0x18ULL, 24, 29)
         | place(extract_bits(instr.simm19, 0, 19), SIMM19_START, SIMM19_END)
         | place(instr.rt, RT_START, RT_END);
}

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
