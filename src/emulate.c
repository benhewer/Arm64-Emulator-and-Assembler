#include <stdlib.h>
#include "data_types.h"


void decode(u32 instruction)
{


  u32 branch_mask = 0b11111110000000000000000000000000;
  u32 masked = (instruction && branch_mask) >> 25;
  u32 op0  = (masked << 3)>>3;
    
  // immediate data process
  if(op0 >> 1 == 0b100)
  {
    printf("immediate");
  } 

  // register data processing
 else if((op0 << 1) >> 1 == 0b101)
  {

    printf("register");
  }

  // branches
 else if(op0 >>1 == 0b101)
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

    else if(masked >> 6 == 0b0)
    {
     printf("load literal");
    }
  }

}

int main(int argc, char **argv) {


  decode(0b10001011000000010001000000000000);

  return EXIT_SUCCESS;
}





