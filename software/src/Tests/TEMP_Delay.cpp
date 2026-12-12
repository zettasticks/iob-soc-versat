#include "testbench.hpp"

void SingleTest(Arena* arena){
   TEMP_Delay_Init();

   RunAccelerator(3);

   Assert_Eq(TEMP_Delay_Res().res,TEMP_Delay_Param().res);
}
