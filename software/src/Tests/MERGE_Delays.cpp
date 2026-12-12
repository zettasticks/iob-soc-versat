#include "testbench.hpp"

void SingleTest(Arena* arena){
   MERGE_Delays_InitD2();

   RunAccelerator(3);

   Assert_Eq(MERGE_Delays_Res().p0.res,MERGE_Delays_Res().r0.res);

   MERGE_Delays_InitD5();

   RunAccelerator(3);

   Assert_Eq(MERGE_Delays_Res().p1.res,MERGE_Delays_Res().r1.res);
}