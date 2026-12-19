#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBaseScale @ 0x4cc8fc

/* FontCharManager_CHAR_DATA_setBaseScale(float, float) */

void __thiscall
FontCharManager_CHAR_DATA_setBaseScale(CHAR_DATA *self,float param_1,float param_2)

{
  *(float *)(((unsigned char *)self) + 0x70) = param_1;
  *(float *)(((unsigned char *)self) + 0x74) = param_2;
  return;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_setBaseScale(0x3cc8fcUL, (void *)static_cast<void (*)(CHAR_DATA *, float, float)>(&FontCharManager_CHAR_DATA_setBaseScale));
