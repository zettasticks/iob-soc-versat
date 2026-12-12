#include "testbench.hpp"

void SingleTest(Arena* arena){
   API_HierarchicalState_Init();
   RunAccelerator(3);
   Assert_Eq(API_HierarchicalState_Res().asStruct.res,5);
   Assert_Eq(API_HierarchicalState_Res().asField,5);
}