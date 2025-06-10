#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "utilities.h"
#include "emulate.h"
#include "defs.h"

void printerr(char *err_msg) {
  fprintf(stderr, "./emulate: %s\n", err_msg);
}

u32 fetch_word(Program_State *prg, int addr) {
  u32 fetched = 0;

  for (int i = 0; i < WORD_SIZE; i++) {
    fetched |= prg->memory[addr + i] << (U8_BITS * i);
  }

  return fetched;
}

void write_word(Program_State *prg, int addr, u32 val) {
  for (int i = 0; i < WORD_SIZE; i++) {
    prg->memory[addr + i] = val & 0xFF;
    val >>= 8;
  }
}

void printState(Program_State *program_state, FILE *output_stream) {
  fprintf(output_stream, "Registers:\n");

  for (int i = 0; i < NUM_GEN_REGISTERS - 1; i++) {
    fprintf(output_stream, "X%02d\t=\t%016lx\n", i, program_state->registers[i].x);
  }

  fprintf(output_stream, "PC\t=\t%016x\n", program_state->program_counter);

  fprintf(output_stream, "PSTATE\t:\t");
  fprintf(output_stream, program_state->pstate.neg_cond ? "N" : "-");
  fprintf(output_stream, program_state->pstate.zero_cond ? "Z" : "-");
  fprintf(output_stream, program_state->pstate.carry_cond ? "C" : "-");
  fprintf(output_stream, program_state->pstate.overflow_cond ? "V" : "-");

  fprintf(output_stream, "\nNon-zero memory:\n");

  for (int addr = 0; addr < MEM_SIZE; addr += WORD_SIZE) {
    u32 value = fetch_word(program_state, addr);

    if (value) {
      fprintf(output_stream, "0x%08x: %08x\n", addr, value);
    }
  }
}

i64 read_reg(Register *r, u8 sf) {
    // i64 is fine cus if we return r.w, the upper 4 bytes are zero
    return sf ? r->x : r->w;
}

void write_reg(Register registers[], int r_idx, i64 val, u8 sf) {
  /*
    when writing to the lower 32 bits of the register
    r.w is set to the lower 32 bits of val (the upper 32 bits are 0)
  */

  if (r_idx == ZERO_REG_ENC) {
    return;
  }

  Register *r = &registers[r_idx];

  if (sf) {
    r->x = val;
  } else {
    // top 32 bits should be set to zero
    r->x = val & 0xFFFFFFFF;
  }
}

uint64_t extract_bits(uint64_t bits, int start, int end) {
  int width = end - start + 1;
  uint64_t mask = width == 64 ? ~0ULL : (1ULL << width) - 1;
  return (bits >> start) & mask;
}

void set_nz_flags(Program_State *prg, i64 result, u8 sf) {
  // get position of sign
  int bit_pos = sf == 0 ? 31 : 63;
  // extract sign
  int sign = extract_bits(result, bit_pos, bit_pos);
  // set N and Z flags
  prg->pstate.neg_cond = sign;
  prg->pstate.zero_cond = extract_bits(result, 0, bit_pos) == 0;
}

u32 place(i32 n, int start, int end) {
  return extract_bits(n << start, 0, end);
}

int read_reg_num(char *reg_name) {
    // instances where the zero register is explicitly used must be hard-coded
    if (strcmp(reg_name, "xzr") == 0 || strcmp(reg_name, "wzr") == 0) {
        return ZERO_REG_ENC;
    }
    return (atoi(reg_name + 1));
}