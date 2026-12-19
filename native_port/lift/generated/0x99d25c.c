#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099d25c @ 0x99d25c

void FUN_0099d25c(long param_1,long *param_2,uint param_3,long *param_4,int param_5) LIFT_C_LABEL("FUN_0099d25c");
void FUN_0099d25c(long param_1,long *param_2,uint param_3,long *param_4,int param_5)

{
  uint uVar1;
  long lVar2;
  long *plVar3;
  long lVar4;
  long lVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  
  uVar1 = *(uint *)(param_1 + 0x88);
  lVar4 = *(long *)(*(long *)(param_1 + 0x288) + 0x30);
  do {
    param_5 = param_5 + -1;
    plVar3 = (long *)(param_4);
    if (param_5 < 0) {
      return;
    }
    while( true ) {
      lVar2 = 0;
      lVar8 = *(long *)(*param_2 + (ulong)param_3 * 8);
      lVar7 = *(long *)(param_2[1] + (ulong)param_3 * 8);
      lVar6 = *(long *)(param_2[2] + (ulong)param_3 * 8);
      param_3 = param_3 + 1;
      param_4 = plVar3 + 1;
      lVar5 = *plVar3;
      if (uVar1 == 0) break;
      do {
        *(char *)(lVar5 + lVar2) =
             (char)((ulong)(*(long *)(lVar4 + (ulong)*(byte *)(lVar8 + lVar2) * 8) +
                            *(long *)(lVar4 + ((ulong)*(byte *)(lVar7 + lVar2) + 0x100) * 8) +
                           *(long *)(lVar4 + ((ulong)*(byte *)(lVar6 + lVar2) + 0x200) * 8)) >> 0x10
                   );
        lVar2 = lVar2 + 1;
      } while ((uint)lVar2 < uVar1);
      param_5 = param_5 + -1;
      plVar3 = (long *)(param_4);
      if (param_5 < 0) {
        return;
      }
    }
  } while( true );
}


static lift_fn_register lift_reg_FUN_0099d25c(0x89d25cUL, (void *)static_cast<void (*)(long, long *, uint, long *, int)>(&FUN_0099d25c));
