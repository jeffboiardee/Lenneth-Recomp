#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setFontType @ 0x4f6f7c

/* XpFont_setFontType(int) */

void __thiscall XpFont_setFontType(XpFont *self,int param_1)

{
  undefined8 uVar1;
  
  *(int *)self = param_1;
  uVar1 = (decltype(uVar1))FontCharResource_getFontTexture(param_1);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar1;
  return;
}


static lift_fn_register lift_reg_XpFont_setFontType(0x3f6f7cUL, (void *)static_cast<void (*)(XpFont *, int)>(&XpFont_setFontType));
