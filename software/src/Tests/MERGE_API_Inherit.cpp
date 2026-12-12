#include "testbench.hpp"

void SingleTest(Arena* arena){
   MERGE_API_Inherit_InitD2();

   RunAccelerator(3);

   Assert_Eq(MERGE_API_Inherit_Res().p0.res,MERGE_API_Inherit_Res().r0.res);

   MERGE_API_Inherit_InitD5();

   RunAccelerator(3);

   Assert_Eq(MERGE_API_Inherit_Res().p1.res,MERGE_API_Inherit_Res().r1.res);
}