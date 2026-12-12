#include "testbench.hpp"

void SingleTest(Arena* arena){

   int validSizes[] = {4};
   {
      for(int test = 0; test < ARRAY_SIZE(validSizes); test++){
         int size = validSizes[test];

         int* data = (int*) PushBytes(arena,sizeof(int) * size);
         int* result = (int*) PushBytes(arena,sizeof(int) * size);

         for(int i = 0; i < size; i++){
            data[i] = i+1;
            result[i] = 0;
         }

         ClearCache(arena);

         API_MERGE_HierMem_InitA(size);
         API_MERGE_HierMem_LoadDataA(data,size);

         RunAccelerator(3);

         API_MERGE_HierMem_SaveDataA(result,size);

         for(int i = 0; i < size; i++){
            Assert_Eq(data[i],result[i]);
         }
      }
   }

   {
      for(int test = 0; test < ARRAY_SIZE(validSizes); test++){
         int size = validSizes[test];

         int* data = (int*) PushBytes(arena,sizeof(int) * size);
         int* result = (int*) PushBytes(arena,sizeof(int) * size);

         for(int i = 0; i < size; i++){
            data[i] = i+1;
            result[i] = 0;
         }

         ClearCache(arena);

         API_MERGE_HierMem_InitB(size);
         API_MERGE_HierMem_LoadDataB(data,size);

         RunAccelerator(3);

         API_MERGE_HierMem_SaveDataB(result,size);

         for(int i = 0; i < size; i++){
            Assert_Eq(data[i],result[i]);
         }
      }
   }
}