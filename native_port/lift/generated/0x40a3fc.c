#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setPartsBlendFunc @ 0x40a3fc

/* ss_CustomSprite_setPartsBlendFunc(int) */

void __thiscall ss_CustomSprite_setPartsBlendFunc(CustomSprite *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x4f0) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_setPartsBlendFunc(0x30a3fcUL, (void *)static_cast<void (*)(CustomSprite *, int)>(&ss_CustomSprite_setPartsBlendFunc));
