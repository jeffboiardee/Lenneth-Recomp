#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSpaceFunc @ 0x4aba8c

/* FLabel_setSpaceFunc(float, bool) */

void __thiscall FLabel_setSpaceFunc(FLabel *self,float param_1,bool param_2)

{
  if ((param_2) || (*(float *)(((unsigned char *)self) + 0x44) != param_1)) {
    *(float *)(((unsigned char *)self) + 0x44) = param_1;
    FLabel_setPositionFunc(self,*(float *)(((unsigned char *)self) + 0x58),*(float *)(((unsigned char *)self) + 0x5c),true);
    return;
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setSpaceFunc(0x3aba8cUL, (void *)static_cast<void (*)(FLabel *, float, bool)>(&FLabel_setSpaceFunc));
