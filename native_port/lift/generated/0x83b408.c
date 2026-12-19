#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Data @ 0x83b408

/* cocos2d_Data_Data(cocos2d::Data const&) */

void __thiscall cocos2d_Data_Data__0x83b408(Data *self,Data *param_1)

{
  void *__src;
  size_t __size;
  void *__dest;
  
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  __src = *(void **)param_1;
  __size = *(size_t *)(((unsigned char *)param_1) + 8);
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  if ((long)__size < 1) {
    return;
  }
  *(size_t *)(((unsigned char *)self) + 8) = __size;
  __dest = malloc(__size);
  *(void **)self = __dest;
  memcpy(__dest,__src,__size);
  return;
}


static lift_fn_register lift_reg_cocos2d_Data_Data__0x83b408(0x73b408UL, reinterpret_cast<void *>(&cocos2d_Data_Data__0x83b408));
