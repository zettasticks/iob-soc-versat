#include "testbench.hpp"

void SingleTest(Arena* arena){
   int* buffer = (int*) PushBytes(arena,sizeof(int) * 1000);
   TEST_CharFunc_Init(buffer);

   RunAccelerator(4);
   ClearCache(arena);

   for(int i = 0; i < 20; i++){
      printf("%d ",buffer[i]);
   }
   printf("\n");
}
