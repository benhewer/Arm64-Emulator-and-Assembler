#include "../instruction_groups.h"
#include "../emulate.h"

#define ADDR_MODE_POST_INDEX 0x1
#define ADDR_MODE_REG 0x2
#define ADDR_MODE_PRE_INDEX 0x3

// Executes a single data transfer instruction, updating the program state accordingly
void exec_single_dt(Program_State *prg, Single_DT instr);
