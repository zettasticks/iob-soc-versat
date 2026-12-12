#include "testbench.hpp"

void SingleTest(Arena* arena){
   int* buffer = (int*) PushBytes(arena,sizeof(int) * 100);

   if(0){
      for(int i = 0; i < 100; i++){
         buffer[i] = GM;
      }

      int expected[] = {
          4,  GM, GM,  8
      };
      // One memory write that has stride 1,0,0,1

      ADDRESSGEN_StridedOutput_Simple(buffer,4);

      RunAccelerator(3);

      ClearCache(arena);

      for(int i = 0; i < 4; i++){
         Assert_Eq(buffer[i],expected[i]);
      }
   }

   if(0){
      for(int i = 0; i < 100; i++){
         buffer[i] = GM;
      }

      int expected[] = {
          4,  8, GM, GM,
         12, 16, GM, GM,
         GM, GM, GM, GM,
         GM, GM, GM, GM
      };

      // One memory write that has stride 1,1,0,0,1,1,0,0
      // Two memory writes with stride 1,1 and 1,1

   /*
       4   8  GM  GM
      12  16  GM  GM
      GM  GM  GM  GM
      GM  GM  GM  GM
   */

      ADDRESSGEN_StridedOutput_Init1(buffer,2,2,4,4);

      RunAccelerator(3);

      ClearCache(arena);

      for(int i = 0; i < 16; i++){
         Assert_Eq(buffer[i],expected[i]);
      }
   }

   if(0){
      for(int i = 0; i < 100; i++){
         buffer[i] = GM;
      }

      int expected[] = {
          4,  8, 20, 24,
         12, 16, 28, 32,
         GM, GM, GM, GM,
         GM, GM, GM, GM
      };

      ADDRESSGEN_StridedOutput_Init2(buffer,2,2,4,4);

      RunAccelerator(3);

      ClearCache(arena);

      for(int i = 0; i < 16; i++){
         Assert_Eq(buffer[i],expected[i]);
      }
   }

   if(0){
      for(int i = 0; i < 100; i++){
         buffer[i] = GM;
      }

      int expected[] = {
          4,  8, GM, GM,
         12, 16, GM, GM,
         GM, GM, 20, 24,
         GM, GM, 28, 32
      };

      // One memory write that has stride 1,1,0,0,1,1,0,0,0,0,1,1,0,0,1,1
      // Two memory writes with stride 1,1,0,0,1,1,0,0 and same (starting at pos of 20)
      // Or Two memory writes with stride 1,1,0,0,1,1,0,0 and 0,0,1,1,0,0,1,1

      ADDRESSGEN_StridedOutput_Init3(buffer,2,2,4,4);

      RunAccelerator(3);

      ClearCache(arena);

      for(int i = 0; i < 16; i++){
         Assert_Eq(buffer[i],expected[i]);
      }
   }

   if(1){
      for(int i = 0; i < 100; i++){
         buffer[i] = GM;
      }

      int expected[] = {
          1,  2, GM, GM,
          3,  4, GM, GM,
         GM, GM,  5,  6,
         GM, GM,  7,  8,
          9, 10, GM, GM,
         11, 12, GM, GM,
         GM, GM, 13, 14,
         GM, GM, 15, 16
      };

      ADDRESSGEN_StridedOutput_Init4(buffer);

      RunAccelerator(3);

      ClearCache(arena);

      for(int i = 0; i < 32; i++){
         Assert_Eq(buffer[i],expected[i]);
      }
   }
}