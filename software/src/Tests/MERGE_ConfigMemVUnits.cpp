#include "testbench.hpp"

void SingleTest(Arena* arena){
   // Config
   {
      MERGE_ConfigMemVUnits_InitConfig(5);

      RunAccelerator(3);

      Assert_Eq(MERGE_ConfigMemVUnits_Res().res,5);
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

         MERGE_ConfigMemVUnits_InitMem(size);
         MERGE_ConfigMemVUnits_LoadData(data,size);

         RunAccelerator(3);

         MERGE_ConfigMemVUnits_SaveData(result,size);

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

         MERGE_ConfigMemVUnits_InitVUnits(data,result,size);

         RunAccelerator(3);

         for(int i = 0; i < size; i++){
            Assert_Eq(data[i],result[i]);
         }
      }
   }
}