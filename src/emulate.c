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

// Decodes the fetched instructions and executes it based on the operation type
static void decode_exec(u32 fetched, Program_State *prg) {
  u8 op0 = extract_bits(fetched, OP0_START, OP0_END);

  if ((op0 >> 1) == DP_IMM) {
    DP_Imm instr = {
      .sf = extract_bits(fetched, DP_SF_START, DP_SF_END),
      .opc = extract_bits(fetched, OPC_START, OPC_END),
      .opi = extract_bits(fetched, OPI_START, OPI_END),
      .operand = (i32) extract_bits(fetched, DP_IMM_OPERAND_START, DP_IMM_OPERAND_END),
      .rd = extract_bits(fetched, RD_START, RD_END)
    };

    assert(fetched == assemble_dp_imm(instr));
    exec_dp_imm(instr, prg);
  } else if (extract_bits(op0, 0, 2) == DP_REG) {
    DP_Reg instr = {
      .sf = extract_bits(fetched, DP_SF_START, DP_SF_END),
      .opc = extract_bits(fetched, OPC_START, OPC_END),
      .M = extract_bits(fetched, M_START, M_END),
      .opr = extract_bits(fetched, OPR_START, OPR_END),
      .rm = extract_bits(fetched, RM_START, RM_END),
      .operand = (i8) extract_bits(fetched, DP_REG_OPERAND_START, DP_REG_OPERAND_END),
      .rn = extract_bits(fetched, RN_START, RN_END),
      .rd = extract_bits(fetched, RD_START, RD_END)
    };

    assert(fetched == assemble_dp_reg(instr));
    exec_dp_reg(prg, instr);
  } else if (!extract_bits(op0, 0, 0) && extract_bits(op0, 2, 2)) {
    // single and load literal here
    if (extract_bits(fetched, 31, 31)) {
      Single_DT instr = {
        .sf = extract_bits(fetched, SDT_SF_START, SDT_SF_END),
        .U = extract_bits(fetched, U_START, U_END),
        .L = extract_bits(fetched, L_START, L_END),
        .offset = (i16) extract_bits(fetched, OFFSET_START, OFFSET_END),
        .xn = extract_bits(fetched, XN_START, XN_END),
        .rt = extract_bits(fetched, RT_START, RT_END)
      };

      assert(fetched == assemble_single_dt(instr));
      exec_single_dt(prg, instr);
    } else {
      Load_Lit instr = {
        .sf = extract_bits(fetched, LL_SF_START, LL_SF_END),
        .simm19 = (i32) extract_bits(fetched, SIMM19_START, SIMM19_END),
        .rt = extract_bits(fetched, RT_START, RT_END)
      };

      assert(fetched == assemble_load_lit(instr));
      exec_load_lit(prg, instr);
    }
  } else if (op0 >> 1 == BRANCHES) {
    // branches
    Branch instr = {
      .flag = extract_bits(fetched, BRANCH_FLAG_START,BRANCH_FLAG_END),
      .operand = (i32) extract_bits(fetched,  BRANCH_OPERAND_START, BRANCH_OPERAND_END)
    };
    assert(fetched == assemble_branch(instr));
    exec_branch(prg, instr);
  } else {
    printerr("Unknown instruction group");
  }
}

// Initialises the program, loads the binary and executes it
int main(int argc, char **argv) {
  FILE *output_stream;

  Program_State program_state;

  for (int i = 0; i < NUM_GEN_REGISTERS; i++) {
    program_state.registers[i].x = 0;
  }

  program_state.program_counter = 0;
  program_state.pstate = (PSTATE_Reg) {
    .neg_cond = 0,
    .zero_cond = 1,
    .carry_cond = 0,
    .overflow_cond = 0
  }; // sets ZF to 1

  memset(program_state.memory, 0, sizeof(program_state.memory));

  if (argc == 1) {
    printerr("binary not provided");
    return EXIT_FAILURE;
  } else if (argc == 2) {
    // file_out not provided
    output_stream = stdout;
  } else if (argc == 3) {
    // file_out provided
    output_stream = fopen(argv[2], "w");
  }
  else {
    printerr("too many arguments provided");
    return EXIT_FAILURE;
  }

  const char *file_in_name = argv[1];

  FILE *bin_file = fopen(file_in_name, "rb");

  if (bin_file == NULL) {
    printerr("binary does not exist");
    return EXIT_FAILURE;
  }

  fseek(bin_file, 0, SEEK_END);
  long filesize = ftell(bin_file);
  rewind(bin_file);

  size_t bytes_read = fread(program_state.memory, 1, filesize, bin_file);

  fclose(bin_file);

  if (bytes_read != filesize) {
    printerr("Failed to read file");
    return EXIT_FAILURE;
  }

  while (1) {
    u32 fetched = fetch_word(&program_state, program_state.program_counter);

    if (fetched == TERMINATE_INSTR) {
      break;
    }

    program_state.program_counter += WORD_SIZE;
    decode_exec(fetched, &program_state);
  }

  printState(&program_state, output_stream);

  return EXIT_SUCCESS;
}
