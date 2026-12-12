#include "testbench.hpp"

void SingleTest(Arena* arena){
   int* buffer = (int*) PushBytes(arena,sizeof(int) * 100);

   if(1){
      TEST_StrobeGen_Test1(buffer);

      RunAccelerator(3);

      ClearCache(arena);

      Assert_Eq(buffer[0],1);
      Assert_Eq(buffer[1],0);
      Assert_Eq(buffer[2],0);
      Assert_Eq(buffer[3],1);
   }
}
