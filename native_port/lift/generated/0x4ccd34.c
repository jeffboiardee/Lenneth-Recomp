#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setShadowColor @ 0x4ccd34

/* FontCharManager_CHAR_DATA_setShadowColor(unsigned int, int) */

void __thiscall FontCharManager_CHAR_DATA_setShadowColor(CHAR_DATA *self,uint param_1,int param_2)

{
  FontCharManager_CHAR_DATA_setShadow(self,*(float *)(((unsigned char *)self) + 0x90),param_1,param_2,false);
  return;
}


static lift_fn_register lift_reg_FontCharManager_CHAR_DATA_setShadowColor(0x3ccd34UL, (void *)static_cast<void (*)(CHAR_DATA *, uint, int)>(&FontCharManager_CHAR_DATA_setShadowColor));
