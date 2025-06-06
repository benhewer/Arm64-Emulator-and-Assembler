#include "../emulate.h"
#include "../instruction_groups.h"

#define extract_shift(N) (N >> 1) & 3

#define SHIFT_LSL 0x0
#define SHIFT_LSR 0x1
#define SHIFT_ASR 0x2
#define SHIFT_ROR 0x3

#define LOGIC_AND 0x0
#define LOGIC_BIC 0x1
#define LOGIC_ORR 0x2
#define LOGIC_ORN 0x3
#define LOGIC_EOR 0x4
#define LOGIC_EON 0x5
#define LOGIC_ANDS 0x6
#define LOGIC_BICS 0x7

#define OPR_MULTIPLY 0x8

// Executes a data processing (register) instruction, updating the program state accordingly
void exec_dp_reg(Program_State *prg, DP_Reg instr);
