#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addObject @ 0x837a00

/* cocos2d_AutoreleasePool_addObject(cocos2d::Ref*) */

void __thiscall cocos2d_AutoreleasePool_addObject(AutoreleasePool *self,Ref *param_1)

{
  undefined8 *puVar1;
  long lVar2;
  Ref *local_30;
  long local_28;
  
  lVar2 = tpidr_el0;
  local_28 = *(long *)(lVar2 + 0x28);
  puVar1 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
  local_30 = (Ref *)(param_1);
  if (puVar1 == *(undefined8 **)(((unsigned char *)self) + 0x10)) {
    lift_vector_push_back<cocos2d::Ref*>((void *)self,&local_30);
  }
  else {
    *puVar1 = (undefined8)(param_1);
    *(undefined8 **)(((unsigned char *)self) + 8) = puVar1 + 1;
  }
  if (*(long *)(lVar2 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_AutoreleasePool_addObject(0x737a00UL, (void *)static_cast<void (*)(AutoreleasePool *, Ref *)>(&cocos2d_AutoreleasePool_addObject));
