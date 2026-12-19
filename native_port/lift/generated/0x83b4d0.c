#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Data @ 0x83b4d0

/* cocos2d_Data_dtor() */

void __thiscall cocos2d_Data_dtor(Data *self)

{
  free(*(void **)self);
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  return;
}


