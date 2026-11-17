#include "testbench.hpp"

void SingleTest(Arena* arena){
   ActivateMergedAccelerator(MergeType_TestMergeChild1);
   MERGE_Simple_Init1(10,5);

   //accelConfig->TestMergeChild1.x.constant = 10;
   //accelConfig->TestMergeChild1.y.constant = 5;

   RunAccelerator(3);

   Assert_Eq(MERGE_Simple_Result().res1.res,15);

   ActivateMergedAccelerator(MergeType_TestMergeChild2);
   MERGE_Simple_Init2(23,3);

   //accelConfig->TestMergeChild2.a.constant = 23;
   //accelConfig->TestMergeChild2.b.constant = 3;

   RunAccelerator(3);

   Assert_Eq(MERGE_Simple_Result().res2.res,20);
}