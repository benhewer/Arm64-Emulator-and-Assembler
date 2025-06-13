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
  u8 op0 = extract_field(fetched, OP0);

  if ((op0 >> 1) == DP_IMM) {
    DP_Imm instr = {
      .sf = extract_field(fetched, DP_SF),
      .opc = extract_field(fetched, OPC),
      .opi = extract_field(fetched, OPI),
      .operand = (i32) extract_field(fetched, DP_IMM_OPERAND),
      .rd = extract_field(fetched, RD)
    };

    assert(fetched == assemble_dp_imm(instr));
    exec_dp_imm(instr, prg);
  } else if (extract_bits(op0, 0, 2) == DP_REG) {
    DP_Reg instr = {
      .sf = extract_field(fetched, DP_SF),
      .opc = extract_field(fetched, OPC),
      .M = extract_field(fetched, M),
      .opr = extract_field(fetched, OPR),
      .rm = extract_field(fetched, RM),
      .operand = (i8) extract_field(fetched, DP_REG_OPERAND),
      .rn = extract_field(fetched, RN),
      .rd = extract_field(fetched, RD)
    };

    assert(fetched == assemble_dp_reg(instr));
    exec_dp_reg(prg, instr);
  } else if (!extract_bits(op0, 0, 0) && extract_bits(op0, 2, 2)) {
    // single and load literal here
    if (extract_bits(fetched, 31, 31)) {
      Single_DT instr = {
        .sf = extract_field(fetched, SDT_SF),
        .U = extract_field(fetched, U),
        .L = extract_field(fetched, L),
        .offset = (i16) extract_field(fetched, OFFSET),
        .xn = extract_field(fetched, XN),
        .rt = extract_field(fetched, RT)
      };

      assert(fetched == assemble_single_dt(instr));
      exec_single_dt(prg, instr);
    } else {
      Load_Lit instr = {
        .sf = extract_field(fetched, LL_SF),
        .simm19 = (i32) extract_field(fetched, SIMM19),
        .rt = extract_field(fetched, RT)
      };

      assert(fetched == assemble_load_lit(instr));
      exec_load_lit(prg, instr);
    }
  } else if (op0 >> 1 == BRANCHES) {
    // branches
    Branch instr = {
      .flag = extract_field(fetched, BRANCH_FLAG),
      .operand = (i32) extract_field(fetched,  BRANCH_OPERAND)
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
