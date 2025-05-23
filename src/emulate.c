#include <stdlib.h>
#include "data_types.h"

int main(int argc, char **argv) {


  decode(0b10001011000000010001000000000000);

  return EXIT_SUCCESS;
}


void decode(u32 instruction)
{


  u32 branch_mask = 0b00011110000000000000000000000000;

  i8 check; 

  u32 masked = (instruction && branch_mask) >> 25;
  printf();
  // will be like 0b0001111
  u32 op0  = (masked << 3)>>3;
  // op0 should be like 0b1111
  printf(masked);
     
  // immediate data process
  if(op0 >> 1 == 0b100)
  {
    printf("immediate");
  } 

  // register data processing
  if((op0 << 1) >> 1 == 0b101)
  {

    printf("register");
  }

  // branches
  if(op0 >>1 == 0b101)
  {
    printf("its abranch");
  }


  
  else
  {
    // single data transfer
    if(masked >> 6 == 0b1)
    {
      printf("single data transfer");
    }

    //load literal

    if(masked >> 6 == 0b0)
    {
     printf("load literal");
    }
  }

}






