#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBackGroundVisible @ 0x422b10

/* CVPDataBase_setBackGroundVisible(bool) */

void __thiscall CVPDataBase_setBackGroundVisible(CVPDataBase *self,bool param_1)

{
  if ((FSprite *)lift_load(&DAT_00c23d68, 0, 8) == (FSprite *)0x0) {
    return;
  }
  FSprite_setVisible(lift_load_arg(&DAT_00c23d68),param_1);
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setBackGroundVisible(0x322b10UL, (void *)static_cast<void (*)(CVPDataBase *, bool)>(&CVPDataBase_setBackGroundVisible));
