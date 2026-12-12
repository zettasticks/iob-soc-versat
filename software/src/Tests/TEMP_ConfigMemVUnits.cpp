#include "testbench.hpp"

void SingleTest(Arena* arena){
   // Config
   {
      TEMP_ConfigMemVUnits_InitConfig(5);

      RunAccelerator(3);

      Assert_Eq(TEMP_ConfigMemVUnits_Res().res,5);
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

         TEMP_ConfigMemVUnits_InitMem(size);
         TEMP_ConfigMemVUnits_LoadData(data,size);

         RunAccelerator(3);

         TEMP_ConfigMemVUnits_SaveData(result,size);

         for(int i = 0; i < size; i++){
            Assert_Eq(result[i],data[i]);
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

         TEMP_ConfigMemVUnits_InitVUnits(data,result,size);

         RunAccelerator(3);

         ClearCache(arena);

         for(int i = 0; i < size; i++){
            Assert_Eq(result[i],data[i]);
         }
      }
   }
}