#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resetParam @ 0x3e3bc8

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CSSBPManager_resetParam(int) */

void __thiscall CSSBPManager_resetParam(CSSBPManager *self,int param_1)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  uVar2 = (decltype(uVar2))lift_load(&_UNK_009c7348, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009c7340, 0, 8);
  *(undefined2 *)(((unsigned char *)self) + (long)param_1 * 0x14 + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + (long)param_1 * 0x14 + 0x68) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + (long)param_1 * 0x14 + 0x60) = uVar1;
  return;
}


static lift_fn_register lift_reg_CSSBPManager_resetParam(0x2e3bc8UL, (void *)static_cast<void (*)(CSSBPManager *, int)>(&CSSBPManager_resetParam));
