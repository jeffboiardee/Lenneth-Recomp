#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setShadowColorOneShot @ 0x4ac384

/* FLabel_setShadowColorOneShot(int, unsigned int) */

void __thiscall FLabel_setShadowColorOneShot(FLabel *self,int param_1,uint param_2)

{
  CHAR_DATA *this_00;
  
  if (((ulong)(long)(param_1 + -1) < (ulong)(*(long *)(((unsigned char *)self) + 8) - *(long *)self >> 3)) &&
     (this_00 = *(CHAR_DATA **)(*(long *)((unsigned char *)self) + (long)(param_1 + -1) * 8),
     this_00 != (CHAR_DATA *)0x0)) {
    FontCharManager_CHAR_DATA_setShadowColor(this_00,param_2 | 0xff000000,-1);
    return;
  }
  return;
}


static lift_fn_register lift_reg_FLabel_setShadowColorOneShot(0x3ac384UL, (void *)static_cast<void (*)(FLabel *, int, uint)>(&FLabel_setShadowColorOneShot));
