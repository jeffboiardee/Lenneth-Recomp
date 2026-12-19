#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisibleAll @ 0x4b0178

/* WindowManager_setVisibleAll(unsigned int) */

void __thiscall WindowManager_setVisibleAll(WindowManager *self,uint param_1)

{
  undefined *puVar1;
  long *plVar2;
  long lVar3;
  long lVar4;
  CVPDataBase *this_00;
  uint uVar5;
  ulong uVar6;
  
  lVar3 = *(long *)self;
  lVar4 = *(long *)(((unsigned char *)self) + 8);
  if (lVar4 == lVar3) {
    uVar5 = 0;
  }
  else {
    uVar6 = 0;
    do {
      if (*(char *)(lVar3 + uVar6 * 0x140 + 0x100) != '\0') {
        WINDOW_DATA_setVisible((WINDOW_DATA *)(lVar3 + uVar6 * 0x140),
                   (1 << (ulong)((uint)uVar6 & 0x1f) & param_1) != 0);
        lVar3 = *(long *)self;
        lVar4 = *(long *)(((unsigned char *)self) + 8);
      }
      uVar5 = (uint)uVar6 + 1;
      uVar6 = (ulong)uVar5;
    } while (uVar6 < (ulong)((lVar4 - lVar3 >> 6) * -0x3333333333333333));
  }
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x28));
  if (plVar2 == (long *)0x0) {
    return;
  }
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004b0224 to 004b0227 has its CatchHandler @ 004b0284 */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x28));
  }
                    /* WARNING: Could not recover jumptable at 0x004b026c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar2 + 0x160), plVar2,(1 << (ulong)(uVar5 & 0x1f) & param_1) != 0 && *(int *)(((unsigned char *)this_00) + 0x14) != 0);
  return;
}


static lift_fn_register lift_reg_WindowManager_setVisibleAll(0x3b0178UL, (void *)static_cast<void (*)(WindowManager *, uint)>(&WindowManager_setVisibleAll));
