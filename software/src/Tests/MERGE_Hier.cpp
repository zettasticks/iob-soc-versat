#include "testbench.hpp"

void SingleTest(Arena* arena){
   // Simple
   {
      MERGE_Hier_InitSimple(5);
      RunAccelerator(3);
      Assert_Eq(MERGE_Hier_Res().resSmple,5);
   }

   // Config
   {
      MERGE_Hier_InitConfig(5);
      RunAccelerator(3);
      Assert_Eq(MERGE_Hier_Res().res,5);
   }

   // Mem
   {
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

         MERGE_Hier_InitMem(size);
         MERGE_Hier_LoadData(data,size);

         RunAccelerator(3);

         MERGE_Hier_SaveData(result,size);

         for(int i = 0; i < size; i++){
            Assert_Eq(data[i],result[i]);
         }
      }
   }

   // VUnits
   {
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

         MERGE_Hier_InitVUnits(data,result,size);

         RunAccelerator(3);

         ClearCache(arena);

         for(int i = 0; i < size; i++){
            Assert_Eq(data[i],result[i]);
         }
      }
   }
}