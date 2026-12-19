#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setVisible @ 0x4aff54

/* WindowManager_WindowFace_setVisible(bool) */

void __thiscall WindowManager_WindowFace_setVisible(WindowFace *self,bool param_1)

{
  undefined *puVar1;
  long *plVar2;
  CVPDataBase *this_00;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  plVar2 = (long *)(*(long **)self);
  if (plVar2 == (long *)0x0) {
    return;
  }
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004aff90 to 004aff93 has its CatchHandler @ 004affd4 */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
    plVar2 = (long *)(*(long **)self);
  }
                    /* WARNING: Could not recover jumptable at 0x004affc0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*plVar2 + 0x160), plVar2,*(int *)(((unsigned char *)this_00) + 0x14) != 0 && param_1);
  return;
}


static lift_fn_register lift_reg_WindowManager_WindowFace_setVisible(0x3aff54UL, (void *)static_cast<void (*)(WindowFace *, bool)>(&WindowManager_WindowFace_setVisible));
