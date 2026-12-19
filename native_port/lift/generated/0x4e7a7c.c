#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004e9ecc(long *param_1) LIFT_C_LABEL("FUN_004e9ecc");
// removeClutCache @ 0x4e7a7c

/* XpTexClutMgr_Impl_removeClutCache(unsigned int, unsigned int const*) */

void XpTexClutMgr_Impl_removeClutCache(uint param_1,uint *param_2)

{
  long lVar1;
  bool bVar2;
  long lVar3;
  long lVar4;
  
  lVar1 = (ulong)param_1 + (ulong)((uint)param_2 >> 0x16 & 0x1ff) * 0x10;
  lVar4 = 0x1389;
  lVar3 = *(long *)(lVar1 + 0xca810);
  do {
    if (lVar3 == lVar1 + 0xca808) {
      return;
    }
    if (*(uint *)(lVar3 + 0x28) == (uint)param_2) {
      FUN_004e9ecc();
      return;
    }
    lVar4 = lVar4 + -1;
    if (lVar4 == 0) {
      return;
    }
    bVar2 = lVar3 != *(long *)(lVar3 + 8);
    lVar3 = *(long *)(lVar3 + 8);
  } while (bVar2);
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_removeClutCache(0x3e7a7cUL, (void *)static_cast<void (*)(uint, uint *)>(&XpTexClutMgr_Impl_removeClutCache));
