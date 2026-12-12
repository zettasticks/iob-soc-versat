#include "testbench.hpp"

void SingleTest(Arena* arena){
   int validSizes[] = {4};

   for(int test = 0; test < ARRAY_SIZE(validSizes); test++){
      int size = validSizes[test];

      int* data = (int*) PushBytes(arena,sizeof(int) * size);
      int* result = (int*) PushBytes(arena,sizeof(int) * size);

      for(int i = 0; i < size; i++){
         data[i] = i+1;
         result[i] = 0;
      }

      ClearCache(arena);

      TEMP_Mem_Init(size);
      TEMP_Mem_LoadData(data,size);

      RunAccelerator(3);

      TEMP_Mem_SaveData(result,size);

      for(int i = 0; i < size; i++){
         Assert_Eq(data[i],result[i]);
      }
   }
}
