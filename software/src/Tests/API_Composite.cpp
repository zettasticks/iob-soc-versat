#include "testbench.hpp"

void SingleTest(Arena* arena){
   int* loadBuffer = (int*) PushBytes(arena,sizeof(int) * 4);
   int* dumpBuffer = (int*) PushBytes(arena,sizeof(int) * 4);

   for(int i = 0; i < 4; i++){
      loadBuffer[i] = i + 1;
   }

   VersatDebugSetStage(1);
   API_Composite_Simple(1,2,4);
   VersatDebugSetStage(2);
   API_Composite_Load(loadBuffer,4);

   VersatDebugSetStage(3);
   RunAccelerator(3);

   VersatDebugSetStage(4);
   API_Composite_Result_Struct res = API_Composite_Result();

   printf("%d\n",res.resA.res);
   printf("%d\n",res.resB.res);

   VersatDebugSetStage(5);
   Assert_Eq(res.resA.res,1);
   Assert_Eq(res.resB.res,2);

   VersatDebugSetStage(6);
   API_Composite_Dump(dumpBuffer,4);

   VersatDebugSetStage(7);
   ClearCache(arena->mem);

   VersatDebugSetStage(8);
   for(int i = 0; i < 4; i++){
      Assert_Eq(i + 1,dumpBuffer[i]);
   }
}