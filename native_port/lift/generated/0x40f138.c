#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setMySeed @ 0x40f138

/* ss_SsEffectRenderEmitter_setMySeed(unsigned int) */

void __thiscall ss_SsEffectRenderEmitter_setMySeed(SsEffectRenderEmitter *self,uint param_1)

{
  long *plVar1;
  int *piVar2;
  int iVar3;
  ulong uVar4;
  
  piVar2 = (int *)(*(int **)(((unsigned char *)self) + 0xb8));
  if (param_1 < 0x20) {
    **(ulong **)(piVar2 + 8) = (ulong)*(uint *)(&DAT_009ca380 + (ulong)param_1 * 4);
    piVar2[0xe] = 1;
    if (1 < *piVar2) {
      iVar3 = 1;
      do {
        plVar1 = (long *)(*(long *)(piVar2 + 8) + (long)iVar3 * 8);
        uVar4 = plVar1[-1];
        *plVar1 = (long)iVar3 + (uVar4 ^ uVar4 >> 0x1e) * 0x6c078965;
        *(ulong *)(*(long *)(piVar2 + 8) + (long)piVar2[0xe] * 8) =
             (ulong)*(uint *)(*(long *)(piVar2 + 8) + (long)piVar2[0xe] * 8);
        iVar3 = piVar2[0xe] + 1;
        piVar2[0xe] = iVar3;
      } while (iVar3 < *piVar2);
    }
  }
  else {
    **(ulong **)(piVar2 + 8) = (ulong)param_1;
    piVar2[0xe] = 1;
    if (1 < *piVar2) {
      iVar3 = 1;
      do {
        plVar1 = (long *)(*(long *)(piVar2 + 8) + (long)iVar3 * 8);
        uVar4 = plVar1[-1];
        *plVar1 = (long)iVar3 + (uVar4 ^ uVar4 >> 0x1e) * 0x6c078965;
        *(ulong *)(*(long *)(piVar2 + 8) + (long)piVar2[0xe] * 8) =
             (ulong)*(uint *)(*(long *)(piVar2 + 8) + (long)piVar2[0xe] * 8);
        iVar3 = piVar2[0xe] + 1;
        piVar2[0xe] = iVar3;
      } while (iVar3 < *piVar2);
    }
  }
  *(uint *)(((unsigned char *)self) + 0x48) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderEmitter_setMySeed(0x30f138UL, (void *)static_cast<void (*)(SsEffectRenderEmitter *, uint)>(&ss_SsEffectRenderEmitter_setMySeed));
