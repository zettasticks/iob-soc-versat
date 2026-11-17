#include "testbench.hpp"

#define MAX_SIZE 1000
#define VALUES 8

/*

TEST_INFO

SPEC_START

module ADDRESSGEN_Advanced(){
   VRead read;
   Mem output;
#
   read -> output;
##
   config Read(addr: Buffer,var1,var2,var3,var4){
      for y 0..var1 {
         for x 0..var2 {
            read = addr[var3 * x + var4 * y];
         }
      }
   }

   config Mem(width){
      for x 0..width {
         output.in0 = x;
      }
   }
}

SPEC_END




*/

void SingleTest(Arena* arena){
   int expectedValues[] = {10,20,30,40,50,60,70,80};
   int* buffer = (int*) PushBytes(arena,sizeof(int) * MAX_SIZE);

   if(1){
      //ResetAccelerator();
      ClearBuffer(buffer,MAX_SIZE);

      buffer[0]  = 10;
      buffer[2]  = 20;
      buffer[4]  = 30;
      buffer[6]  = 40;
      buffer[5]  = 50;
      buffer[7]  = 60;
      buffer[9]  = 70;
      buffer[11] = 80;

      ADDRESSGEN_Advanced_Read(buffer,2,4,2,5);
      ADDRESSGEN_Advanced_Mem(VALUES);

      ClearCache(buffer);
      RunAccelerator(3);

      int result[VALUES];
      for(int i = 0; i < VALUES; i++){
         result[i] = VersatUnitRead(TOP_output_addr,i);
      }

      Assert_Eq(result,expectedValues,VALUES,"1");
   }

   if(1){
      ResetAccelerator();
      ClearBuffer(buffer,MAX_SIZE);
      buffer[0]   = 10;
      buffer[2]   = 20;
      buffer[4]   = 30;
      buffer[6]   = 40;
      buffer[100] = 50;
      buffer[102] = 60;
      buffer[104] = 70;
      buffer[106] = 80;

      ADDRESSGEN_Advanced_Read(buffer,2,4,2,100);
      ADDRESSGEN_Advanced_Mem(VALUES);

      ClearCache(buffer);
      RunAccelerator(3);

      int result[VALUES];
      for(int i = 0; i < VALUES; i++){
         result[i] = VersatUnitRead(TOP_output_addr,i);
      }

      Assert_Eq(result,expectedValues,VALUES,"2");
   }

   if(1){
      ResetAccelerator();
      ClearBuffer(buffer,MAX_SIZE);
      buffer[0]  = 10;
      buffer[5]  = 20;
      buffer[4]  = 30;
      buffer[9]  = 40;
      buffer[8]  = 50;
      buffer[13] = 60;
      buffer[12] = 70;
      buffer[17] = 80;

      ADDRESSGEN_Advanced_Read(buffer,4,2,5,4);
      ADDRESSGEN_Advanced_Mem(VALUES);

      ClearCache(buffer);
      RunAccelerator(3);

      int result[VALUES];
      for(int i = 0; i < VALUES; i++){
         result[i] = VersatUnitRead(TOP_output_addr,i);
      }

      Assert_Eq(result,expectedValues,VALUES,"3");
   }

   if(1){
      ResetAccelerator();
      ClearBuffer(buffer,MAX_SIZE);
      buffer[0]  = 10;
      buffer[5]  = 20;
      buffer[10] = 30;
      buffer[15] = 40;
      buffer[2]  = 50;
      buffer[7]  = 60;
      buffer[12] = 70;
      buffer[17] = 80;

      ADDRESSGEN_Advanced_Read(buffer,2,4,5,2);
      ADDRESSGEN_Advanced_Mem(VALUES);

      ClearCache(buffer);
      RunAccelerator(3);

      int result[VALUES];
      for(int i = 0; i < VALUES; i++){
         result[i] = VersatUnitRead(TOP_output_addr,i);
      }

      Assert_Eq(result,expectedValues,VALUES,"4");
   }
}