#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPositionXFunc @ 0x4ac4c8

/* FLabel_setPositionXFunc(float, bool) */

void __thiscall FLabel_setPositionXFunc(FLabel *self,float param_1,bool param_2)

{
  if ((param_2) || (*(float *)(((unsigned char *)self) + 0x58) != param_1)) {
    *(float *)(((unsigned char *)self) + 0x58) = param_1;
    FLabel_setPositionFunc(self,param_1,*(float *)(((unsigned char *)self) + 0x5c),true);
    return;
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setPositionXFunc(0x3ac4c8UL, (void *)static_cast<void (*)(FLabel *, float, bool)>(&FLabel_setPositionXFunc));
