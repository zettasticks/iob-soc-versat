#include "testbench.hpp"

void SingleTest(Arena* arena){
   API_GenLoops_Init();

   RunAccelerator(3);

   auto res = API_GenLoops_Res();

   Assert_Eq(res.r0,1);
   Assert_Eq(res.r1,2);
}