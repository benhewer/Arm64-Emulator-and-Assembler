#include "instruction_groups.h"
#include "instructions/branch.h"
#include "defs.h"

u32 dump_branch(Branch instr) {
    return (instr.flag << 30) | (0x5 << 26) | (instr.operand & ((1 << 26) - 1));
}