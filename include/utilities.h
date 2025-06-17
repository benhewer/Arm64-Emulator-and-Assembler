#include <stdio.h>
#include "defs.h"
#include "emulate.h"

// Compares two strings for equality
#define str_eq(a, b) strcmp(a, b) == 0

// sign extend a x-bit value to a y-bit value
#define sign_extend_mask(X, Y) (((1UL << (Y - X)) - 1) << X)
#define sign_extend(N, X, Y)    N | ((N >> (X - 1)) & 1 ? sign_extend_mask(X, Y) : 0)

// allocated heap memory for a struct
#define NEW(s) malloc(sizeof(struct s))

// Reads a value from a register, either as a 64-bit or 32-bit value based on the sf flag
i64 read_reg(Register *r, u8 sf);

// Writes a value to a register, either as a 64-bit or 32-bit value based on the sf flag
void write_reg(Register registers[], int r_idx, i64 val, u8 sf);

// Prints an error message to stderr in a standardised format
void printerr(char *err_msg);

// Fetches a 32-bit word from memory at a specified address
u32 fetch_word(Program_State *prg, int addr);

// Writes a 32-bit word to memory at the specified address
void write_word(Program_State *prg, int addr, u32 value);

// Prints the current state of the program (registers, program counter, flags and non-zero memory) to an output stream
void printState(Program_State *program_state, FILE *output_stream);

// Extracts a specified range of bits from a 64-bit value
u64 extract_bits(u64 bits, int start, int end);

// Extracts a field 
#define extract_field(val, field) extract_bits(val, field##_START, field##_END)

// Sets the Negative (N) and Zero (Z) flags based on the result of an operation
void set_nz_flags(Program_State *prg, i64 result, u8 sf);

// Places a value (n) at a specific bit position range (start to end)
u32 place(i32 n, int start, int end);

// Places a field
#define place_field(val, field) place(val, field##_START, field##_END)

// Returns: an int in range 0-31 for a given register string
// Usage: read_reg_num ( str )
// Ex: read_reg_num ( "w21" ) -> 21
int read_reg_num(char *reg_name);
