#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// makeBetaTexture @ 0x4e7374

/* XpTexClutMgr_Impl_makeBetaTexture() */

void __thiscall XpTexClutMgr_Impl_makeBetaTexture(XpTexClutMgr_Impl *self)

{
  long lVar1;
  undefined4 local_60;
  undefined8 local_5c;
  undefined8 uStack_54;
  undefined8 local_4c;
  undefined8 uStack_44;
  undefined8 local_3c;
  undefined8 uStack_34;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  local_4c = 0;
  uStack_34 = 0;
  local_3c = 0;
  uStack_54 = 0;
  local_5c = 0;
  local_60 = 2;
  uStack_44 = 0x100000000;
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x30), self,&local_60);
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_makeBetaTexture(0x3e7374UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_makeBetaTexture));
