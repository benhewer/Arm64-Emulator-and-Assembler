#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defs.h"
#include "emulate.h"
#include "utilities.h"

#include "instruction_groups.h"
#include "instructions/dp_imm.h"
#include "instructions/dp_reg.h"
#include "instructions/single_dt.h"
#include "instructions/load_lit.h"
#include "instructions/branch.h"

static void decode_exec(u32 fetched, Program_State *prg) {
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
    exec_dp_imm(instr, prg);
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
      assert(fetched == assemble_single_dt(instr));

      exe_single_dt_instr(prg, instr);
    } else {
      Load_Lit instr = {
        extract_bits(fetched, LL_SF_START, LL_SF_END),
        (i32) extract_bits(fetched, SIMM19_START, SIMM19_END),
        extract_bits(fetched, RT_START, RT_END)
      };
      assert(fetched == assemble_load_lit(instr));
      exec_load_lit(prg, instr);
    }
  } else if (op0 >> 1 == BRANCHES) {
    // branches
      Branch instr = {
        extract_bits(fetched, BRANCH_FLAG_START,BRANCH_FLAG_END),
        extract_bits(fetched,  BRANCH_OPERAND_START, BRANCH_OPERAND_END)
      };
      assert(fetched == assemble_branch(instr));
      exec_branch(prg, instr);
  } else {
    // Error ...
  }
}


int main(int argc, char **argv) {
  FILE *output_stream;

  Program_State cpu;

  for (int i = 0; i < NUM_GEN_REGISTERS; i++) {
    cpu.registers[i].x = 0; 
  }

  cpu.program_counter = 0;
  cpu.pstate = (PSTATE_Reg) {0, 1, 0, 0}; // sets ZF to 1
  memset(cpu.memory, 0, sizeof(cpu.memory));

  if (argc == 1) {
    printerr("binary not provided");
    return EXIT_FAILURE;
  } else if (argc == 2) {
    // file_out not provided
    output_stream = stdout;
  } else if (argc == 3) {
    // file_out provided
    char *file_out = argv[2];
    output_stream = fopen(file_out, "w");
  }
  else {
    printerr("too many arguments provided");
    return EXIT_FAILURE;
  }

  char *file_in_name = argv[1];

  FILE *bin_file = fopen(file_in_name, "rb");

  if (bin_file == NULL) {
    printerr("binary does not exist");
    return EXIT_FAILURE;
  }

  fseek(bin_file, 0, SEEK_END);
  long filesize = ftell(bin_file);
  rewind(bin_file);

  size_t bytes_read = fread(cpu.memory, 1, filesize, bin_file);

  fclose(bin_file);

  if (bytes_read != filesize) {
    printerr("Failed to read file");
    return EXIT_FAILURE;
  }

  while (1) {
    u32 fetched = fetch_word(&cpu, cpu.program_counter);
  
    if (fetched == TERMINATE_INSTR) {
      break;
    }

    cpu.program_counter += WORD_SIZE;
    decode_exec(fetched, &cpu);
  }

  printState(&cpu, output_stream);

  return EXIT_SUCCESS;
}
