#define NUM_GEN_REGISTERS 31
#define MEM_SIZE 2 << 20
#define U8_BITS 8

typedef union {
  i32 w; // lower 32 bit of reg
  i64 x; // all 64 bits of reg  
} Register;

struct PSTATE_Reg {
  u8 neg_cond : 1;
  u8 zero_cond : 1;
  u8 carry_cond : 1;
  u8 overflow_cond : 1;
};

struct Program_State {
  Register registers[NUM_GEN_REGISTERS];
  u64 program_counter;
  struct PSTATE_Reg pstate;
  u8 memory[MEM_SIZE];
};