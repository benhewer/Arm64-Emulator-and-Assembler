#include "instruction_groups.h"
#include "defs.h"
#include "utilities.h"
#include "parse/branch.h"

// This function handles conditional branching based on flags stored in the program state
static void cond_branch(u8 cond, i64 offset, Program_State *prg) {
    u8 z = prg->pstate.zero_cond; 
    u8 n = prg->pstate.neg_cond;
    u8 v = prg->pstate.overflow_cond;
    int *pc = &prg->program_counter;

    switch (cond) {
        case BRANCH_EQ:
            if (z == 1) {
                *pc += offset;
            }
            break;

        case BRANCH_NE:
            if (z == 0){
                *pc += offset;
            }
            break;

        case BRANCH_GE:
            if (n == v) {
                *pc += offset;
            }
            break;

        case BRANCH_LT:
            if (n != v) {
                *pc += offset;
            }
            break;

        case BRANCH_GT:
            if (z == 0 && n == v) {
                *pc += offset;
            }
            break;

        case BRANCH_LE:
            if (!(z == 0 && n == v)) {
                *pc += offset;
            }
            break;

        case BRANCH_AL:
            *pc += offset;
            break;

        default:
        // Error ...
            break;
    }
}

void exec_branch(Program_State* prg, Branch branch) {
    i32 operand = sign_extend(branch.operand, 26, 32);

    i64 offset;
    u8 xn;
    i32 simm19;

    switch(branch.flag) {
        case BRANCH_UNCONDITIONAL:
            offset = ((operand - 1) * WORD_SIZE);
            prg->program_counter += offset;
            break;

            case BRANCH_REGISTER:
            // extracts the xn register address
            xn = extract_bits(operand, 5, 9);
            // prg->registers[xn] gets the actual register
            // & makes it into an address
            Register *n = &prg->registers[xn];
            prg->program_counter = read_reg(n, 1);
            break;

        case BRANCH_CONDITIONAL:
            //extracting simm19 and cond
            simm19 = sign_extend(extract_bits(operand, 5, 23), 19, 32);
            u8 cond = extract_bits(operand,0,3);

            offset = (simm19 - 1) * WORD_SIZE;
            cond_branch(cond, offset, prg);
            break;

        default:
            //error
            break;
    }
}
