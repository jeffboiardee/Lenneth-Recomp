#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPositionYFunc @ 0x4ac510

/* FLabel_setPositionYFunc(float, bool) */

void __thiscall FLabel_setPositionYFunc(FLabel *self,float param_1,bool param_2)

{
  if ((param_2) || (*(float *)(((unsigned char *)self) + 0x5c) != param_1)) {
    *(float *)(((unsigned char *)self) + 0x5c) = param_1;
    FLabel_setPositionFunc(self,*(float *)(((unsigned char *)self) + 0x58),param_1,true);
    return;
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setPositionYFunc(0x3ac510UL, (void *)static_cast<void (*)(FLabel *, float, bool)>(&FLabel_setPositionYFunc));
