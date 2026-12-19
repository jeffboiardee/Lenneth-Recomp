#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setNameMenu @ 0x426e4c

/* CMenuBase_setNameMenu(char const*) */

void __thiscall CMenuBase_setNameMenu(CMenuBase *self,char *param_1)

{
  strncpy((char *)(((unsigned char *)self) + 0xc),param_1,0x40);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4b) = 0x0;
  return;
}


static lift_fn_register lift_reg_CMenuBase_setNameMenu(0x326e4cUL, (void *)static_cast<void (*)(CMenuBase *, char *)>(&CMenuBase_setNameMenu));
