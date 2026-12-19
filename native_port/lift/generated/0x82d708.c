#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setFrameSize @ 0x82d708

/* cocos2d_GLView_setFrameSize(float, float) */

void __thiscall cocos2d_GLView_setFrameSize__0x82d708(GLView *self,float param_1,float param_2)

{
  long lVar1;
  ulong uVar2;
  alignas(8) unsigned char aSStack_40[0x8];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  cocos2d_Size_Size((Size *)aSStack_40,param_1,param_2);
  lift_assign_blob((Size *)(((unsigned char *)self) + 0xc),(Size *)aSStack_40);
  uVar2 = (decltype(uVar2))cocos2d_Size_equals((Size *)(((unsigned char *)self) + 0x14),(Size *)lift_load(&PTR_ZERO_00bc2620, 0, 8));
  if ((uVar2 & 1) != 0) {
    lift_assign_blob((Size *)(((unsigned char *)self) + 0x14),(Size *)(((unsigned char *)self) + 0xc));
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLView_setFrameSize(0x72d708UL, (void *)static_cast<void (*)(GLView *, float, float)>(&cocos2d_GLView_setFrameSize__0x82d708));
