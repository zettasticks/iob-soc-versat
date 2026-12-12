#include "testbench.hpp"

void SingleTest(Arena* arena){
   TEMP_SameConnection_Init(2);
   RunAccelerator(3);

   auto res = TEMP_SameConnection_Res();
   Assert_Eq(res.res,4);
}
