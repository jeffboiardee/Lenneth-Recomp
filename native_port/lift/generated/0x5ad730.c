#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CValkyrieFieldApp @ 0x5ad730

/* Field_CValkyrieFieldApp_CValkyrieFieldApp() */

void __thiscall Field_CValkyrieFieldApp_CValkyrieFieldApp(CValkyrieFieldApp *self)

{
  undefined *puVar1;
  
  CPSApp_CPSApp((CPSApp *)self);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc3a90, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined **)self = puVar1 + 0x10;
  return;
}


static lift_fn_register lift_reg_Field_CValkyrieFieldApp_CValkyrieFieldApp(0x4ad730UL, (void *)static_cast<void (*)(CValkyrieFieldApp *)>(&Field_CValkyrieFieldApp_CValkyrieFieldApp));
