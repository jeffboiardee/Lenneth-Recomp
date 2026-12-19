#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CPSApp @ 0x4fea10

/* CPSApp_CPSApp() */

void __thiscall CPSApp_CPSApp(CPSApp *self)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc0b20, 0, 8);
  ((unsigned char *)self)[8] = (unsigned char)0x0;
  *(undefined **)self = puVar1 + 0x10;
  AfxSetApp(self);
  return;
}


static lift_fn_register lift_reg_CPSApp_CPSApp(0x3fea10UL, (void *)static_cast<void (*)(CPSApp *)>(&CPSApp_CPSApp));
