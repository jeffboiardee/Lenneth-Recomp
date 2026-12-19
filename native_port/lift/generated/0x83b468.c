#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// copy @ 0x83b468

/* cocos2d_Data_copy(unsigned char const*, long) */

void __thiscall cocos2d_Data_copy(Data *self,uchar *param_1,long param_2)

{
  void *__dest;
  
  free(*(void **)self);
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  if (param_2 < 1) {
    return;
  }
  *(long *)(((unsigned char *)self) + 8) = param_2;
  __dest = malloc(param_2);
  *(void **)self = __dest;
  memcpy(__dest,param_1,param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_Data_copy(0x73b468UL, (void *)static_cast<void (*)(Data *, uchar *, long)>(&cocos2d_Data_copy));
