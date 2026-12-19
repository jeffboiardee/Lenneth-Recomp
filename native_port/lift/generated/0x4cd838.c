#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getBaseExW @ 0x4cd838

/* FontCharManager_CHAR_DATA_getBaseExW() const */

float __thiscall FontCharManager_CHAR_DATA_getBaseExW(CHAR_DATA *self)

{
  float fVar1;
  
  fVar1 = *(float *)(((unsigned char *)self) + 0x80) * 0.299;
  if (*(int *)(((unsigned char *)self) + 0x60) != 0x20) {
    fVar1 = *(float *)(((unsigned char *)self) + 0x80);
  }
  return fVar1;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_getBaseExW(0x3cd838UL, (void *)static_cast<float (*)(CHAR_DATA *)>(&FontCharManager_CHAR_DATA_getBaseExW));
