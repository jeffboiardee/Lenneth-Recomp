#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeSubScreenShow @ 0x43fc28

/* CMenuTitle_changeSubScreenShow(bool) */

void __thiscall CMenuTitle_changeSubScreenShow(CMenuTitle *self,bool param_1)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x161) = 0x1;
  ((unsigned char *)self)[0x162] = (unsigned char)param_1;
  ((unsigned char *)self)[0x160] = (unsigned char)param_1;
  return;
}


static lift_fn_register lift_reg_CMenuTitle_changeSubScreenShow(0x33fc28UL, (void *)static_cast<void (*)(CMenuTitle *, bool)>(&CMenuTitle_changeSubScreenShow));
