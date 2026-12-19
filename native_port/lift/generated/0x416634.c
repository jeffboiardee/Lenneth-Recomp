#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AppMain @ 0x416634

/* AppMain_AppMain() */

void __thiscall AppMain_AppMain(AppMain *self)

{
  undefined *puVar1;
  
  *(undefined4 *)(((unsigned char *)self) + 0x10) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc34e8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined **)self = puVar1 + 0x10;
  return;
}


static lift_fn_register lift_reg_AppMain_AppMain(0x316634UL, (void *)static_cast<void (*)(AppMain *)>(&AppMain_AppMain));
