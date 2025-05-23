#include <stdlib.h>
#include <data_types.h>

#define NUM_GEN_REGISTERS 31 
#define MEM_SIZE 2 << 20 

struct PSTATE_Reg {
  u8 neg_cond : 1;
  u8 zero_cond : 1;
  u8 carry_cond : 1;
  u8 overflow_cond : 1;
}


struct Program_State {
  i64* registers[NUM_GEN_REGISTERS];
  u64* program_counter;
  PSTATE_Reg* pstate;
  i64* memory;
}

int main(int argc, char **argv) {
  i64* memory[MEM_SIZE];  

  return EXIT_SUCCESS;
}
