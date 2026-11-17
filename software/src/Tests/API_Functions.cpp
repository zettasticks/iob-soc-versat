#include "testbench.hpp"

void SingleTest(Arena* arena){
   API_Functions_Init(0,5,2,0);

   RunAccelerator(3);

   auto res = API_Functions_Res();

   Assert_Eq(res.r0,3);
   Assert_Eq(res.r1,3);
   Assert_Eq(res.r2,3);
   Assert_Eq(res.r3,3);
   Assert_Eq(res.r4,3);
}