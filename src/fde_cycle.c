#include <stdio.h>
#include <stdlib.h>
#include "data_types.h"
#include "instruction_groups.h"
#include "fde_cycle.h"
#include "emulate.h"

u32 extract_bits(u32 bits, int start, int end) {
    return (bits >> start) & (((1 << (end - start + 1)) - 1));
}

void decode(u32 fetched, Program_State *prg) {
  u8 op0 = extract_bits(fetched, OP0_START, OP0_END);
  printf("fetched value: %x\n", fetched);
  if ((op0 >> 1) == DP_IMM) {
    puts("dp_imm reached init");

    DP_Imm instr = {
      extract_bits(fetched, DP_SF_START, DP_SF_END),
      extract_bits(fetched, OPC_START, OPC_END),
      extract_bits(fetched, OPI_START, OPI_END),
      extract_bits(fetched, DP_IMM_OPERAND_START, DP_IMM_OPERAND_END),
      extract_bits(fetched, RD_START, RD_END)
    };

    printf("[%x, %x, %x, %x, %x]\n", instr.sf, instr.opc, instr.opi, instr.operand, instr.rd);
  } else if ((op0 & 0b111) == DP_REG) {
    puts("dp_reg reached init");
    printf("%x\n", fetched);

    DP_Reg instr = {
      extract_bits(fetched, DP_SF_START, DP_SF_END),
      extract_bits(fetched, OPC_START, OPC_END),
      extract_bits(fetched, M_START, M_END),
      extract_bits(fetched, OPR_START, OPR_END),
      extract_bits(fetched, RM_START, RM_END),
      extract_bits(fetched, DP_REG_OPERAND_START, DP_REG_OPERAND_END),
      extract_bits(fetched, RN_START, RN_END),
      extract_bits(fetched, RD_START, RD_END)
    };

    printf("[%x, %x, %x, %x, %x, %x, %x, %x]\n", instr.sf, instr.opc, instr.M, instr.opr, instr.rm, instr.operand, instr.rn, instr.rd);

    
  } else if (!(op0 & 1) && (op0 >> 2) & 1) {
    // single and load literal here
    Single_DT instr = {
      extract_bits(fetched, SDT_SF_START, SDT_SF_END),
      extract_bits(fetched, L_START, L_END),
      extract_bits(fetched, OFFSET_START, OFFSET_END),
      extract_bits(fetched, XN_START, XN_END),
      extract_bits(fetched, RT_START, RT_END),
    };
  } else if (op0 >> 1 == BRANCHES) {
    // branches
      Branch instr = {
        extract_bits(fetched,  BRANCH_OPERAND_START, BRANCH_OPERAND_END)
      };
  } else {
    // Error ...
  }

}

// void decode(u32 instruction, Program_State* program_state)
// {
//   u32 branch_mask  = 0b11111110000000000000000000000000;
//   u32 reg_mask     = 0b00000000000000000000000000011111;
//   u32 operand_mask = 0b00000001111111111111111111100000;

//   u32 masked = (instruction & branch_mask) >> 25;
//   u32 operand_masked = (operand_mask & instruction) >> 5;
//   u8 op0  = (masked << 3)>>3;
//   i8 imm   = 0b100;
//   i8 reg   = 0b101;

//   // immediate data process
//   if(op0 >> 1 == imm) {
//     DP_Imm dp;

//     dp.sf = masked >> 6;
//     dp.opc = (masked << 1)>> 5;
//     dp.opi = (operand_masked >> 18);
//     dp.operand = (operand_masked <<3)>>3;
//     dp.rd  = instruction & reg_mask;

//     exe_dp_imm_instr(dp, program_state);
//   }

//   // register data processing
//  else if((op0 << 1) >> 1 == reg)
//   {

//     DP_Reg reg;
//     reg.sf = instruction >> 31;
//     reg.opc = (masked << 1)>> 5;
//     reg.M = (masked << 3) >> 6;
//     reg.opr= (operand_masked << 1) >> 17;
//     reg.rm = (operand_masked << 5) >> 16;
//     reg.operand = (operand_masked << 10) >> 15;
//     reg.rn = (operand_masked << 16) >> 16;
//     reg.rd = instruction & reg_mask;

//     exe_dp_reg_instr(reg, program_state);
//     printf("register");
//   }

//   // branches
//  else if(op0 >>1 == reg)
//   {
//     Branch branch;
//     branch.operand = (instruction<<4)>> 4;
//     exe_branch_instr(branch, program_state);
//     printf("its abranch");
//   }



//   else
//   {
//     // single data transfer
//     if(masked >> 6 == 0b1)
//     {
//         Single_DT single;
//         single.sf = (masked << 1) >> 6;
//         single.U = (operand_masked << 1) >>20;
//         single.L      =  (operand_masked << 3) >> 23;
//         single.offset = (operand_masked<< 4) >> 9;
//         single.xn     = (operand_masked << 16) >> 16;
//         single.rt =instruction & reg_mask;

//         exe_single_dt_instr(single, program_state);
//         printf("single data transfer");
//     }

//     //load literal
//     else if(masked >> 6 == 0b0)
//     {

//         Load_Lit lit;
//         lit.sf = (masked << 1) >> 6;
//         lit.simm19 = (operand_masked << 2) >> 2;
//         lit.rt = instruction & reg_mask;
//         exe_load_lit_instr(lit, program_state);
//         printf("load literal");
//     }
//   }
// }
