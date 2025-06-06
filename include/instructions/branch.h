#include "../instruction_groups.h"
#include "../defs.h"
#include "../utilities.h"

#define BRANCH_UNCONDITIONAL 0
#define BRANCH_REGISTER 3
#define BRANCH_CONDITIONAL 1

#define BRANCH_EQ 0x0
#define BRANCH_NE 0x1
#define BRANCH_GE 0xA
#define BRANCH_LT 0xB
#define BRANCH_GT 0xC
#define BRANCH_LE 0xD
#define BRANCH_AL 0xE

// Executes a branch instruction, updating the program state accordingly
void exec_branch(Program_State* prg, Branch branch);
