#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSizeFunc @ 0x4ac68c

/* FLabel_setSizeFunc(float, float, bool) */

void __thiscall FLabel_setSizeFunc(FLabel *self,float param_1,float param_2,bool param_3)

{
  float fVar1;
  float fVar2;
  long *plVar3;
  long *plVar4;
  long lVar5;
  ulong uVar6;
  
  if (((!param_3) && (*(float *)(((unsigned char *)self) + 0x3c) == param_1)) && (*(float *)(((unsigned char *)self) + 0x40) == param_2))
  {
    return;
  }
  plVar3 = (long *)(*(long **)self);
  plVar4 = (long *)(*(long **)(((unsigned char *)self) + 8));
  *(float *)(((unsigned char *)self) + 0x3c) = param_1;
  *(float *)(((unsigned char *)self) + 0x40) = param_2;
  *(float *)(((unsigned char *)self) + 0x50) = param_1 / (float)(int)*(short *)(((unsigned char *)self) + 0x8a);
  *(float *)(((unsigned char *)self) + 0x54) = param_2 / (float)(int)*(short *)(((unsigned char *)self) + 0x8c);
  if (plVar4 != plVar3) {
    fVar1 = *(float *)(((unsigned char *)self) + 0x48);
    fVar2 = *(float *)(((unsigned char *)self) + 0x4c);
    uVar6 = 0;
    lVar5 = *plVar3;
    while( true ) {
      if (lVar5 == 0) {
        FontCharManager_CHAR_DATA_setSize((CHAR_DATA *)0x0,fVar1 * param_1,fVar2 * param_2);
        plVar3 = (long *)(*(long **)self);
        plVar4 = (long *)(*(long **)(((unsigned char *)self) + 8));
      }
      uVar6 = uVar6 + 1;
      if ((ulong)((long)plVar4 - (long)plVar3 >> 3) <= uVar6) break;
      lVar5 = plVar3[uVar6];
    }
  }
  FLabel_setPositionFunc(self,*(float *)(((unsigned char *)self) + 0x58),*(float *)(((unsigned char *)self) + 0x5c),true);
  return;
}


static lift_fn_register lift_reg_FLabel_setSizeFunc(0x3ac68cUL, (void *)static_cast<void (*)(FLabel *, float, float, bool)>(&FLabel_setSizeFunc));
