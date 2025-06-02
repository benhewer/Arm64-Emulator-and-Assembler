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
    /* printf("%x\n", place(0, 31, 31));
    printf("%x\n", place(instr.sf, LL_SF_START, LL_SF_END));
    printf("%x\n", place(0x18ULL, 24, 29));
    printf("%x\n", place(instr.simm19, SIMM19_START, SIMM19_END));
    printf("%x\n", place(instr.rt, RT_START, RT_END)); */


    return place(0, 31, 31)
         | place(instr.sf, LL_SF_START, LL_SF_END)
         | place(0x18ULL, 24, 29)
         | place(extract_bits(instr.simm19, 0, 19), SIMM19_START, SIMM19_END)
         | place(instr.rt, RT_START, RT_END);
} 