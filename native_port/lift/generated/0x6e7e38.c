#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CValkyrieTitleApp @ 0x6e7e38

/* Title_CValkyrieTitleApp_dtor() */

void __thiscall Title_CValkyrieTitleApp_dtor(CValkyrieTitleApp *self)

{
  CPSApp_dtor((CPSApp *)self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_Title_CValkyrieTitleApp_dtor(0x5e7e38UL, (void *)static_cast<void (*)(CValkyrieTitleApp *)>(&Title_CValkyrieTitleApp_dtor));
