#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setWindowType @ 0x4afea0

/* WindowManager_setWindowType(int) */

void __thiscall WindowManager_setWindowType(WindowManager *self,int param_1)

{
  undefined *puVar1;
  long *plVar2;
  CVPDataBase *this_00;
  int *piVar3;
  
  piVar3 = (int *)(*(long *)((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x20) * 0x140 + 0xf4);
  if (*piVar3 != param_1) {
    WINDOW_DATA_clear((WINDOW_DATA *)(*(long *)((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x20) * 0x140));
    *piVar3 = param_1;
    puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x28));
    if (plVar2 != (long *)0x0) {
      if (*(long *)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8) == 0) {
        this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004aff08 to 004aff0b has its CatchHandler @ 004aff40 */
        CVPDataBase_CVPDataBase(this_00);
        *(CVPDataBase **)puVar1 = this_00;
        plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x28));
      }
                    /* WARNING: Could not recover jumptable at 0x004aff2c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      lift_icall((void *)(*plVar2 + 0x160), plVar2,0);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_setWindowType(0x3afea0UL, (void *)static_cast<void (*)(WindowManager *, int)>(&WindowManager_setWindowType));
