#include <stdlib.h>
#include "data_types.h"
#include "instruction_groups.h"


typedef union{
    i32 raw;
    DP_Imm imm;
} DP_Imm_union;




void decode(u32 instruction, Program_State* program_state)
{


  u32 branch_mask  = 0b11111110000000000000000000000000;
  u32 reg_mask     = 0b00000000000000000000000000011111;
  u32 operand_mask = 0b00000001111111111111111111100000;

  u32 masked = (instruction & branch_mask) >> 25;
  u32 operand_masked = (operand_mask & instruction) >> 5;
  u8 op0  = (masked << 3)>>3;
  i8 imm   = 0b100;
  i8 reg   = 0b101;


    
  // immediate data process
  if(op0 >> 1 == imm)
  {
     DP_Imm dp;

    // DP_Imm.sf = masked >> 6;
    // DP_Imm.opc = (masked << 1)>> 5;
    // DP_Imm.opi = (operand_masked >> 18);
    // DP_Imm.operand = (operand_masked <<3)>>3;
    // DP_Imm.rd  = instruction & reg_mask;

    exe_dp_imm_instr(dp, program_state);
    
  } 

  // register data processing
 else if((op0 << 1) >> 1 == reg)
  {

    DP_Reg reg;
    DP_Reg.sf = instruction >> 31;
    DP_Reg.opc = (masked << 1)>> 5; 
    DP_Reg.M = (masked << 3) >> 6;
    DP_Reg.opr= (operand_masked << 1) >> 17;
    DP_Reg.rm = (operand_masked << 5) >> 16;
    DP_Reg.operand = (operand_masked << 10) >> 15;
    DP_Reg.rn = (operand_masked << 16) >> 16;
    DP_Reg.rd = instruction & reg_mask;

    exe_dp_reg_instr(reg, program_state);
    printf("register");
  }

  // branches
 else if(op0 >>1 == reg)
  {
    Branch branch;
    Branch.operand = (instruction<<4)>> 4;
    exe_branch_instr(branch, program_state);
    printf("its abranch");
  }


  
  else
  {
    // single data transfer
    if(masked >> 6 == 0b1)
    {
        Single_DT single;
        Single_DT.sf = (masked << 1) >> 6;
        Single_DT.U = (operand_masked << 1) >>20;
        Single_DT.L      =  (operand_masked << 3) >> 23;
        Single_DT.offset = (operand_masked<< 4) >> 9;
        Single_DT.xn     = (operand_masked << 16) >> 16;
        Single_DT.rt =instruction & reg_mask;
    
        exe_single_dt_instr(single, program_state);
        printf("single data transfer");
    }

    //load literal
    else if(masked >> 6 == 0b0)
    {
        
        Load_Lit lit;
        Load_Lit.sf = (masked << 1) >> 6;
        Load_Lit.simm19 = (operand_masked << 2) >> 2;
        Load_Lit.rt = instruction & reg_mask;
        exe_load_lit_instr(lit, program_state);
        printf("load literal");
    }
  }

}

int main(int argc, char **argv) {


  //decode(0b10001011000000010001000000000000, null);

  return EXIT_SUCCESS;
}





