#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "defs.h"
#include "instruction_groups.h"
#include "fde_cycle.h"
#include "emulate.h"

#include "instructions/dp_imm.h"
#include "instructions/dp_reg.h"
#include "instructions/single_dt.h"
#include "instructions/load_lit.h"
#include "instructions/branch.h"
#include "utilities.h"

void decode(u32 fetched, Program_State *prg) {
  u8 op0 = extract_bits(fetched, OP0_START, OP0_END);
  if ((op0 >> 1) == DP_IMM) {

    DP_Imm instr = {
      extract_bits(fetched, DP_SF_START, DP_SF_END),
      extract_bits(fetched, OPC_START, OPC_END),
      extract_bits(fetched, OPI_START, OPI_END),
      extract_bits(fetched, DP_IMM_OPERAND_START, DP_IMM_OPERAND_END),
      extract_bits(fetched, RD_START, RD_END)
    };
    assert(fetched == assemble_dp_imm(instr));
    exe_dp_imm_instr(instr, prg);
  } else if (extract_bits(op0, 0, 2) == DP_REG) {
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
    assert(fetched == assemble_dp_reg(instr));

    exec_dp_reg(prg, instr);

  } else if (!(op0 & 1) && (op0 >> 2) & 1) {
    // single and load literal here
    if (fetched >> 31) {
      Single_DT instr = {
        extract_bits(fetched, SDT_SF_START, SDT_SF_END),
        extract_bits(fetched, U_START, U_END),
        extract_bits(fetched, L_START, L_END),
        extract_bits(fetched, OFFSET_START, OFFSET_END),
        extract_bits(fetched, XN_START, XN_END),
        extract_bits(fetched, RT_START, RT_END)
      };
      printf("fetched: %x, dumped: %x\n", fetched, assemble_single_dt(instr));
      assert(fetched == assemble_single_dt(instr));

      exe_single_dt_instr(prg, instr);
    } else {
      Load_Lit instr = {
        extract_bits(fetched, LL_SF_START, LL_SF_END),
        (i32) extract_bits(fetched, SIMM19_START, SIMM19_END),
        extract_bits(fetched, RT_START, RT_END)
      };
      assert(fetched == assemble_load_lit(instr));
      load_lit(prg, instr);
    }
  } else if (op0 >> 1 == BRANCHES) {
    // branches
      Branch instr = {
        extract_bits(fetched, BRANCH_FLAG_START,BRANCH_FLAG_END),
        extract_bits(fetched,  BRANCH_OPERAND_START, BRANCH_OPERAND_END)
      };
      assert(fetched == assemble_branch(instr));
      decode_branch(prg, instr);
  } else {
    // Error ...
  }
}
