#include "testbench.hpp"

void SingleTest(Arena* arena){
  EXAMPLE_PROFILE_Init();

  RunAccelerator(1);

  VersatProfileReset();

  RunAccelerator(1);

  VersatProfile profile = VersatProfileGet();
  Assert_Eq((iptr) profile.runCount,1);
  Assert_Eq((iptr) profile.runningCycles,12);

  RunAccelerator(1);

  Assert_Eq(EXAMPLE_PROFILE_Res().result,EXAMPLE_PROFILE_Res().expected);

  VersatProfileReset();
  profile = VersatProfileGet();
  Assert_Eq(profile.runCount,0);
  Assert_Eq(profile.runningCycles,0);
}
