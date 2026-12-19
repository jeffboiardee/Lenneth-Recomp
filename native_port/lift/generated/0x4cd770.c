#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getExW @ 0x4cd770

/* FontCharManager_CHAR_DATA_getExW() const */

float __thiscall FontCharManager_CHAR_DATA_getExW(CHAR_DATA *self)

{
  ulong uVar1;
  float fVar2;
  float fVar3;
  
  fVar3 = *(float *)(((unsigned char *)self) + 0x80);
  uVar1 = FontCharResource_isFontTypeGenTool(*(uint *)(((unsigned char *)self) + 0xb4));
  fVar2 = fVar3 + -2.0;
  if ((uVar1 & 1) == 0) {
    fVar2 = fVar3;
  }
  fVar3 = fVar2 * 0.299;
  if (*(int *)(((unsigned char *)self) + 0x60) != 0x20) {
    fVar3 = fVar2;
  }
  if (*(long *)self != 0) {
    fVar3 = fVar3 + *(float *)(((unsigned char *)self) + 0x88);
  }
  fVar2 = *(float *)(((unsigned char *)self) + 0x68);
  fVar3 = fVar3 * fVar2 * *(float *)(((unsigned char *)self) + 0x70);
  if ((*(float *)(((unsigned char *)self) + 0x94) != 0.0) && (*(long *)(((unsigned char *)self) + 0x20) != 0)) {
    fVar3 = fVar3 + *(float *)(((unsigned char *)self) + 0x70) * fVar2 * *(float *)(((unsigned char *)self) + 0x94);
  }
  if ((*(float *)(((unsigned char *)self) + 0x90) != 0.0) && (*(long *)(((unsigned char *)self) + 0x18) != 0)) {
    fVar3 = fVar3 + fVar2 * *(float *)(((unsigned char *)self) + 0x90) * 0.345;
  }
  return fVar3;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_getExW(0x3cd770UL, (void *)static_cast<float (*)(CHAR_DATA *)>(&FontCharManager_CHAR_DATA_getExW));
