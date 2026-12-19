#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setBackGroundOrder @ 0x422b60

/* CVPDataBase_setBackGroundOrder(unsigned int) */

void __thiscall CVPDataBase_setBackGroundOrder(CVPDataBase *self,uint param_1)

{
  if ((FSprite *)lift_load(&DAT_00c23d68, 0, 8) == (FSprite *)0x0) {
    return;
  }
  FSprite_setOrder(lift_load_arg(&DAT_00c23d68),param_1);
  return;
}


static lift_fn_register lift_reg_CVPDataBase_setBackGroundOrder(0x322b60UL, (void *)static_cast<void (*)(CVPDataBase *, uint)>(&CVPDataBase_setBackGroundOrder));
