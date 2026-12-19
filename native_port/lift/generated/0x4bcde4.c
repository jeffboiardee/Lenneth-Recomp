#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setCustomSpriteSetString @ 0x4bcde4

/* CommonDialog_setCustomSpriteSetString(int, int, char const*) */

void __thiscall
CommonDialog_setCustomSpriteSetString(CommonDialog *self,int param_1,int param_2,char *param_3)

{
  bool bVar1;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  
  lVar2 = *(long *)(((unsigned char *)self) + 0x2b8);
  if (*(long *)(((unsigned char *)self) + 0x2c0) - lVar2 != 0) {
    uVar3 = 0;
    uVar4 = 1;
    do {
      if (*(int *)(lVar2 + uVar3 * 0x10 + 8) == param_1) {
        CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(lVar2 + uVar3 * 0x10),(char *)(ulong)(uint)param_2,param_3);
        return;
      }
      bVar1 = uVar4 < (ulong)(*(long *)(((unsigned char *)self) + 0x2c0) - lVar2 >> 4);
      uVar3 = uVar4;
      uVar4 = (ulong)((int)uVar4 + 1);
    } while (bVar1);
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_setCustomSpriteSetString(0x3bcde4UL, (void *)static_cast<void (*)(CommonDialog *, int, int, char *)>(&CommonDialog_setCustomSpriteSetString));
