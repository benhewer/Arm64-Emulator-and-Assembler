#include "../instruction_groups.h"
#include "../utilities.h"
#include "../emulate.h"
#include "dp.h"

#define DP_IMM_ARITHMETIC 0x2
#define DP_IMM_WIDE_MOVE 0x5

#define OPC_MOVN 0x0
#define OPC_MOVZ 0x2
#define OPC_MOVK 0x3

typedef struct {
    u8 hw     : 2;
    u16 imm16 : 16;
} Wide_Move_Op;

// Executes a data processing (immediate) instruction, updating the program state accordingly
void exec_dp_imm(DP_Imm instr, Program_State *prg);
