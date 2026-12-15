#include "testbench.hpp"

#define MAX_SIZE 2

void CalculateConv(float* output,float* features,float* weights,int size,int imageSize,int startX){
   float sum = 0.0f;
   for(int y = 0; y < size; y++){
      for(int x = 0; x < size; x++){
         sum += features[y*imageSize + (x + startX)] * weights[y*size + x];
      }
   }
   output[startX] = sum;
}

void SingleTest(Arena* arena){
   int kernelSize = 3;
   int imageSize = 4;
   int xSize = 2;

   auto params = API_DivWorkGrid_Params();
   printf("X: %d | Y: %d\n",params.x,params.y);

#if 1
   float features[] = {1.0f,2.0f,3.0f,4.0f,
                       5.0f,6.0f,7.0f,8.0f,
                       9.0f,10.0f,11.0f,12.0f,
                       13.0f,14.0f,15.0f,16.0f};

   float weights[] = {1.0f,2.0f,3.0f,4.0f,
                       5.0f,6.0f,7.0f,8.0f,
                       9.0f,10.0f,11.0f,12.0f,
                       13.0f,14.0f,15.0f,16.0f};
#endif

   float* computedVersat = (float*) PushBytes(arena,sizeof(float) * 2);
   ClearBuffer((int*) computedVersat,2);

   float* computedSoft = (float*) PushBytes(arena,sizeof(float) * 2);
   ClearBuffer((int*) computedSoft,2);

   int kernelW = kernelSize;
   int kernelH = kernelSize;

   API_DivWorkGrid_Conv(features,kernelW,kernelH,imageSize,xSize);
   API_DivWorkGrid_Weight(weights,kernelW,kernelH,xSize);
   API_DivWorkGrid_Out(computedVersat,2,kernelW,kernelH);

   RunAccelerator(3);
   ClearCache(computedVersat);

   for(int x = 0; x < xSize; x++){
      CalculateConv(computedSoft,features,weights,kernelSize,imageSize,x);
   }
   //CalculateConv(computedSoft,features,weights,kernelSize,imageSize,0);

   for(int x = 0; x < xSize; x++){
      printf("%f %f\n",computedSoft[x],computedVersat[x]);
      Assert_Eq(computedSoft[x],computedVersat[x]);
   }
}
