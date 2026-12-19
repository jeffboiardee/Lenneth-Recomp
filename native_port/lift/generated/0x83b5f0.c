#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// fastSet @ 0x83b5f0

/* cocos2d_Data_fastSet(unsigned char*, long) */

void __thiscall cocos2d_Data_fastSet(Data *self,uchar *param_1,long param_2)

{
  *(uchar **)self = param_1;
  *(long *)(((unsigned char *)self) + 8) = param_2;
  return;
}


static lift_fn_register lift_reg_cocos2d_Data_fastSet(0x73b5f0UL, (void *)static_cast<void (*)(Data *, uchar *, long)>(&cocos2d_Data_fastSet));
