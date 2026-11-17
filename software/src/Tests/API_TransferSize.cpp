#include "testbench.hpp"

void SingleTest(Arena* arena){
   int data[8] = {0,1,2,3,4,5,6,7};
   int buffer[8] = {};

   VersatVarSpec width = {};
   width.min = 1;
   width.max = 8;
   width.order = 1;

   int size = API_TransferSize_Simple_Size(1<<15,&width);
   Assert_Eq(size,4);
   Assert_Eq(width.value,1);

   int size2 = API_TransferSize_Simple_Size(1<<4,&width);
   Assert_Eq(size2,1024);
   Assert_Eq(width.value,8);
}