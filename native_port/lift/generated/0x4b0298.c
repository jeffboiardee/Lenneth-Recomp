#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// deleteAll @ 0x4b0298

/* WindowManager_deleteAll() */

void __thiscall WindowManager_deleteAll(WindowManager *self)

{
  bool bVar1;
  undefined *puVar2;
  long *plVar3;
  CVPDataBase *this_00;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  
  lVar4 = *(long *)self;
  if (*(long *)(((unsigned char *)self) + 8) != lVar4) {
    uVar5 = 0;
    uVar6 = 1;
    do {
      WINDOW_DATA_clear((WINDOW_DATA *)(lVar4 + uVar5 * 0x140));
      lVar4 = *(long *)self;
      bVar1 = uVar6 < (ulong)((*(long *)(((unsigned char *)self) + 8) - lVar4 >> 6) * -0x3333333333333333);
      uVar5 = uVar6;
      uVar6 = (ulong)((int)uVar6 + 1);
    } while (bVar1);
  }
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x28));
  if (plVar3 == (long *)0x0) {
    return;
  }
  if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) == 0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004b0318 to 004b031b has its CatchHandler @ 004b0350 */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar2 = this_00;
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x28));
  }
                    /* WARNING: Could not recover jumptable at 0x004b033c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar3 + 0x160), plVar3,0);
  return;
}


static lift_fn_register lift_reg_WindowManager_deleteAll(0x3b0298UL, (void *)static_cast<void (*)(WindowManager *)>(&WindowManager_deleteAll));
