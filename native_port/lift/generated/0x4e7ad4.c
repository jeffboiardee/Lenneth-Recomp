#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// texClutCacheClearAll @ 0x4e7ad4

/* XpTexClutMgr_Impl_texClutCacheClearAll() */

void __thiscall XpTexClutMgr_Impl_texClutCacheClearAll(XpTexClutMgr_Impl *self)

{
  long lVar1;
  undefined8 local_30;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  local_30 = 0x200040000000000;
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x70), self,&local_30);
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_XpTexClutMgr_Impl_texClutCacheClearAll(0x3e7ad4UL, (void *)static_cast<void (*)(XpTexClutMgr_Impl *)>(&XpTexClutMgr_Impl_texClutCacheClearAll));
