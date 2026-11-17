#include "testbench.hpp"

void SingleTest(Arena* arena){
   RunAccelerator(3);

   VersatDebugState debug = VersatDebugGetState();

   int* bufferIn = (int*) PushBytes(arena,sizeof(int) * 10);
   int* bufferOut = (int*) PushBytes(arena,sizeof(int) * 10);

   for(int i = 0; i < 10; i++){
      bufferIn[i] = 100 * (i+1);
      bufferOut[i] = 0;
   }

   ClearCache(bufferIn);

   DEBUG_Transfers_Simple(bufferIn,bufferOut,10);

   RunAccelerator(3);

   //Assert_Eq(debug.databusIsActive,0);
}
