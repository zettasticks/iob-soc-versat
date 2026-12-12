#include "testbench.hpp"

void SingleTest(Arena* arena){
   TEMP_SimpleConstToReg_Init(5);
   RunAccelerator(3);
   Assert_Eq(TEMP_SimpleConstToReg_Res().res,5);
}
