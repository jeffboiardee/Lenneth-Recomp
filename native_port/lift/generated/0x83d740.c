#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getMatrix @ 0x83d740

/* cocos2d_Director_getMatrix(cocos2d::MATRIX_STACK_TYPE) const */

long __thiscall cocos2d_Director_getMatrix(Director *self,int param_2)

{
  ulong uVar1;
  
  if (param_2 == 2) {
    uVar1 = (*(long *)(((unsigned char *)self) + 0x98) + *(long *)(((unsigned char *)self) + 0x90)) - 1;
    self = (decltype(self))(((unsigned char *)self) + 0x78);
  }
  else if (param_2 == 1) {
    uVar1 = (*(long *)(((unsigned char *)self) + 0x68) + *(long *)(((unsigned char *)self) + 0x60)) - 1;
    self = (decltype(self))(((unsigned char *)self) + 0x48);
  }
  else {
    uVar1 = (*(long *)(((unsigned char *)self) + 0x38) + *(long *)(((unsigned char *)self) + 0x30)) - 1;
    self = (decltype(self))(((unsigned char *)self) + 0x18);
  }
  return *(long *)(*(long *)((unsigned char *)self) + (uVar1 >> 3 & 0x1ffffffffffffff8)) + (uVar1 & 0x3f) * 0x40;
}


static lift_fn_register lift_reg_cocos2d_Director_getMatrix(0x73d740UL, (void *)static_cast<long (*)(Director *, int)>(&cocos2d_Director_getMatrix));
