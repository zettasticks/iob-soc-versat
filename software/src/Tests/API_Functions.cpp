#include "testbench.hpp"

struct ValuesAndExpected{
   int a;
   int b;
   int c;
   int d;
   int expectedSize;
   int expectedLow;
   int expectedHigh;
};

void SingleTest(Arena* arena){
   // Start,End,Number of Units,Unit Index

   ValuesAndExpected values[] = {{0,4,2,0,2,0,2},
                                 {0,4,2,1,2,2,4}};

   for(ValuesAndExpected v : values){
      auto res = API_Functions_Res(v.a,v.b,v.c,v.d);
      printf("%d %d %d\n",res.size,res.low,res.high);
      printf("%d %d %d\n",res.size2,res.low2,res.high2);
      printf("%d %d %d\n",res.size3,res.low3,res.high3);
      Assert_Eq(res.size,v.expectedSize);
      Assert_Eq(res.low,v.expectedLow);
      Assert_Eq(res.high,v.expectedHigh);
      printf("\n");
   }

#if 0
   // A = kernelH
   // B = kernelW
   // C = y
   // D = x
   auto res = API_Functions_Res(3,3,0,0);
   printf("%d %d %d %d %d %d %d %d %d \n",res.t1,res.t2,res.t3,res.t4,res.t5,res.t6,res.t7,res.t8,res.t9);
   res = API_Functions_Res(3,3,0,1);
   printf("%d %d %d %d %d %d %d %d %d \n",res.t1,res.t2,res.t3,res.t4,res.t5,res.t6,res.t7,res.t8,res.t9);
   res = API_Functions_Res(3,3,1,0);
   printf("%d %d %d %d %d %d %d %d %d \n",res.t1,res.t2,res.t3,res.t4,res.t5,res.t6,res.t7,res.t8,res.t9);
   res = API_Functions_Res(3,3,1,1);
   printf("%d %d %d %d %d %d %d %d %d \n",res.t1,res.t2,res.t3,res.t4,res.t5,res.t6,res.t7,res.t8,res.t9);
#endif
}
