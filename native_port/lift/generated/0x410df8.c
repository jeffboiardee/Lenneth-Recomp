#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TranslationMatrix @ 0x410df8

/* ss_TranslationMatrix(float*, float, float, float) */

void ss_TranslationMatrix(float *param_1,float param_2,float param_3,float param_4)

{
  param_1[2] = 0.0;
  param_1[3] = 0.0;
  param_1[0] = 0.0;
  param_1[1] = 0.0;
  param_1[6] = 0.0;
  param_1[7] = 0.0;
  param_1[4] = 0.0;
  param_1[5] = 0.0;
  param_1[10] = 0.0;
  param_1[0xb] = 0.0;
  param_1[8] = 0.0;
  param_1[9] = 0.0;
  param_1[0xe] = 0.0;
  param_1[0xf] = 0.0;
  param_1[0xc] = 0.0;
  param_1[0xd] = 0.0;
  *param_1 = 1.0;
  param_1[5] = 1.0;
  param_1[10] = 1.0;
  param_1[0xc] = param_2;
  param_1[0xd] = param_3;
  param_1[0xe] = param_4;
  param_1[0xf] = 1.0;
  return;
}


static lift_fn_register lift_reg_ss_TranslationMatrix(0x310df8UL, (void *)static_cast<void (*)(float *, float, float, float)>(&ss_TranslationMatrix));
