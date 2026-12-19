#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setShadowColorOneShot @ 0x4ac340

/* FLabel_setShadowColorOneShot(int, int, int, int) */

void __thiscall
FLabel_setShadowColorOneShot(FLabel *self,int param_1,int param_2,int param_3,int param_4)

{
  CHAR_DATA *this_00;
  
  if (((ulong)(long)(param_1 + -1) < (ulong)(*(long *)(((unsigned char *)self) + 8) - *(long *)self >> 3)) &&
     (this_00 = *(CHAR_DATA **)(*(long *)((unsigned char *)self) + (long)(param_1 + -1) * 8),
     this_00 != (CHAR_DATA *)0x0)) {
    FontCharManager_CHAR_DATA_setShadowColor(this_00,param_2 << 0x10 | (param_3 & 0xffU) << 8 | param_4 & 0xffU | 0xff000000,-1);
    return;
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setShadowColorOneShot(0x3ac340UL, (void *)static_cast<void (*)(FLabel *, int, int, int, int)>(&FLabel_setShadowColorOneShot));
