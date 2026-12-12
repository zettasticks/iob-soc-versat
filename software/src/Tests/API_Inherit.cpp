#include "testbench.hpp"

void SingleTest(Arena* arena){
   API_Inherit_Init(5);
   RunAccelerator(3);
   Assert_Eq(API_Inherit_Res().res,5);
}
