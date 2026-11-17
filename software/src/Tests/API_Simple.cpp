#include "testbench.hpp"

void SingleTest(Arena* arena){
   VersatDebugGetState();

   VersatDebugSetStage(1);

   API_Simple_Init(123);

   VersatDebugSetStage(2);

   RunAccelerator(3);

   VersatDebugSetStage(3);

   API_Simple_Result_Struct r = API_Simple_Result();

   VersatDebugSetStage(4);

   printf("%d\n",r.res);

   Assert_Eq(r.res,123);
}