#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getVisibleAll @ 0x4affe8

/* WindowManager_getVisibleAll() */

uint __thiscall WindowManager_getVisibleAll(WindowManager *self)

{
  long lVar1;
  undefined *puVar2;
  ulong uVar3;
  uint uVar4;
  CVPDataBase *this_00;
  uint uVar5;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  lVar1 = *(long *)self;
  if (*(long *)(((unsigned char *)self) + 8) - lVar1 == 0) {
    uVar4 = 0;
    uVar5 = 0;
  }
  else {
    uVar3 = 0;
    uVar4 = 0;
    do {
      if ((*(char *)(lVar1 + uVar3 * 0x140 + 0x100) != '\0') &&
         (*(char *)(lVar1 + uVar3 * 0x140 + 0x101) != '\0')) {
        uVar4 = 1 << (ulong)((uint)uVar3 & 0x1f) | uVar4;
      }
      uVar5 = (uint)uVar3 + 1;
      uVar3 = (ulong)uVar5;
    } while (uVar3 < (ulong)((*(long *)(((unsigned char *)self) + 8) - lVar1 >> 6) * -0x3333333333333333));
  }
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004b0088 to 004b008b has its CatchHandler @ 004b00d4 */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar2 = this_00;
  }
  if (((*(int *)(((unsigned char *)this_00) + 0x14) != 0) && (*(long **)(((unsigned char *)self) + 0x28) != (long *)0x0)) &&
     (uVar3 = lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x28) + 0x168), *(long **)(((unsigned char *)self) + 0x28)), (uVar3 & 1) != 0)) {
    uVar4 = 1 << (ulong)(uVar5 & 0x1f) | uVar4;
  }
  return uVar4;
}


static lift_fn_register lift_reg_WindowManager_getVisibleAll(0x3affe8UL, (void *)static_cast<uint (*)(WindowManager *)>(&WindowManager_getVisibleAll));
