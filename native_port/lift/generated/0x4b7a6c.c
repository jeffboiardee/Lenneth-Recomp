#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addHeight @ 0x4b7a6c

/* FontCharResource_ChFontTable_addHeight(int) const */

float __thiscall FontCharResource_ChFontTable_addHeight(ChFontTable *self,int param_1)

{
  float fVar1;
  float fVar2;
  
  fVar1 = 0.0;
  if (param_1 == 0) {
    fVar1 = 0.0;
    switch(*(undefined4 *)self) {
    case 0x31:
    case 0x34:
    case 0x41:
    case 0x68:
    case 0x69:
    case 0x6a:
      fVar1 = 1.0;
      break;
    case 0x4c:
      fVar1 = -1.0;
      break;
    case 0x4d:
    case 0x4e:
    case 0x59:
      fVar1 = 0.2;
      break;
    case 0x50:
      fVar1 = 0.4;
      break;
    case 0x54:
    case 0x66:
      fVar1 = 0.5;
      break;
    case 0x58:
      fVar1 = 0.52;
      break;
    case 0x65:
      fVar1 = 0.1;
      break;
    case 0x6d:
    case 0x6e:
      fVar1 = -0.5;
      break;
    case 0x6f:
      fVar1 = 0.05;
    }
  }
  fVar2 = (float)(int)*(short *)(((unsigned char *)self) + 0x12);
  if (*(short *)(((unsigned char *)self) + 0x12) < 0) {
    fVar2 = 0.0;
  }
  return fVar1 + fVar2;
}


static lift_fn_register lift_reg_FontCharResource_ChFontTable_addHeight(0x3b7a6cUL, (void *)static_cast<float (*)(ChFontTable *, int)>(&FontCharResource_ChFontTable_addHeight));
