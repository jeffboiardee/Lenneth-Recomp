#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0040ea94(void);
// apply @ 0x87261c

/* cocos2d_VertexAttribValue_apply() */

void __thiscall cocos2d_VertexAttribValue_apply(VertexAttribValue *self)

{
  long lVar1;
  long *plVar2;
  undefined8 local_30;
  long local_28;
  
  lVar1 = tpidr_el0;
  local_28 = *(long *)(lVar1 + 0x28);
  if (((unsigned char *)self)[9] != (unsigned char)0x0) {
    if (((unsigned char *)self)[8] == (unsigned char)0x0) {
      glVertexAttribPointer
                (**(undefined4 **)self,*(undefined4 *)(((unsigned char *)self) + 0x10),*(undefined4 *)(((unsigned char *)self) + 0x14),
                 ((unsigned char *)self)[0x18],*(undefined4 *)(((unsigned char *)self) + 0x1c),*(undefined8 *)(((unsigned char *)self) + 0x20));
    }
    else {
      local_30 = *(undefined8 *)self;
      plVar2 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x10) + 0x20));
      if (plVar2 == (long *)0x0) {
                    /* WARNING: Subroutine does not return */
        FUN_0040ea94();
      }
      lift_icall((void *)(*plVar2 + 0x30), plVar2,&local_30);
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_VertexAttribValue_apply(0x77261cUL, (void *)static_cast<void (*)(VertexAttribValue *)>(&cocos2d_VertexAttribValue_apply));
