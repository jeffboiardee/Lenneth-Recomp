#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetOffsetUV @ 0x3e7f40

/* CSprSSBP_StInfoSSAE_SetOffsetUV(char const*, float, float) */

void __thiscall
CSprSSBP_StInfoSSAE_SetOffsetUV__0x3e7f40(StInfoSSAE *self,char *param_1,float param_2,float param_3)

{
  int iVar1;
  int iVar2;
  long lVar3;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0x4c8);
  if (0 < iVar1) {
    lVar3 = 0;
    do {
      iVar2 = strcmp(*(char **)(((unsigned char *)self) + lVar3 * 8 + 0x4d0),param_1);
      if (iVar2 == 0) {
        iVar2 = (int)lVar3;
        if (iVar1 + -1 <= iVar2) {
          iVar2 = 0;
        }
        *(float *)(((unsigned char *)self) + 0x88) = param_2;
        *(float *)(((unsigned char *)self) + 0x8c) = param_3;
        *(float *)(((unsigned char *)self) + 0x90) = (float)iVar2;
        return;
      }
      lVar3 = lVar3 + 1;
    } while (lVar3 < iVar1);
  }
  return;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_SetOffsetUV__0x3e7f40(0x2e7f40UL, reinterpret_cast<void *>(&CSprSSBP_StInfoSSAE_SetOffsetUV__0x3e7f40));
