#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setShadowARGB @ 0x4ccf94

/* FontCharManager_CHAR_DATA_setShadowARGB(unsigned int) */

void __thiscall FontCharManager_CHAR_DATA_setShadowARGB(CHAR_DATA *self,uint param_1)

{
  FontCharManager_CHAR_DATA_setShadow(self,*(float *)(((unsigned char *)self) + 0x90),param_1 & 0xffffff,param_1 >> 0x18,false);
  return;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_setShadowARGB(0x3ccf94UL, (void *)static_cast<void (*)(CHAR_DATA *, uint)>(&FontCharManager_CHAR_DATA_setShadowARGB));
