#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// sethasPremultipliedAlpha @ 0x40a40c

/* ss_CustomSprite_sethasPremultipliedAlpha(int) */

void __thiscall ss_CustomSprite_sethasPremultipliedAlpha(CustomSprite *self,int param_1)

{
  *(int *)(((unsigned char *)self) + 0x4e8) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_CustomSprite_sethasPremultipliedAlpha(0x30a40cUL, (void *)static_cast<void (*)(CustomSprite *, int)>(&ss_CustomSprite_sethasPremultipliedAlpha));
