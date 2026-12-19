#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setNextScene @ 0x83cd6c

/* cocos2d_Director_setNextScene() */

void __thiscall cocos2d_Director_setNextScene__0x83cd6c(Director *self)

{
  bool bVar1;
  long lVar2;
  long *plVar3;
  
  plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0x140));
  if (plVar3 == (long *)0x0) {
    bVar1 = false;
    lVar2 = *(long *)(((unsigned char *)self) + 0x148);
    if (lVar2 != 0) goto LAB_0083cdc4;
LAB_0083cde0:
    if (plVar3 != (long *)0x0) {
      lift_icall((void *)(*plVar3 + 0x328), plVar3);
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x140) + 800), *(long **)(((unsigned char *)self) + 0x140));
    }
    if (((unsigned char *)self)[0x150] != (unsigned char)0x0) {
      if (*(long **)(((unsigned char *)self) + 0x140) == (long *)0x0) goto LAB_0083ce2c;
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x140) + 0x330), *(long **)(((unsigned char *)self) + 0x140));
    }
  }
  else {
    lVar2 = lift_dynamic_cast(plVar3,lift_load(&PTR_typeinfo_00bc42a0, 0, 8),lift_load(&PTR_typeinfo_00bc0a10, 0, 8),0);
    bVar1 = lVar2 != 0;
    lVar2 = *(long *)(((unsigned char *)self) + 0x148);
    if (lVar2 == 0) goto LAB_0083cde0;
LAB_0083cdc4:
    lVar2 = lift_dynamic_cast(lVar2,lift_load(&PTR_typeinfo_00bc42a0, 0, 8),lift_load(&PTR_typeinfo_00bc0a10, 0, 8),0);
    if (lVar2 == 0) goto LAB_0083cde0;
  }
  if (*(Ref **)(((unsigned char *)self) + 0x140) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x140));
  }
LAB_0083ce2c:
  *(Ref **)(((unsigned char *)self) + 0x140) = *(Ref **)(((unsigned char *)self) + 0x148);
  cocos2d_Ref_retain(*(Ref **)(((unsigned char *)self) + 0x148));
  *(undefined8 *)(((unsigned char *)self) + 0x148) = 0;
  if ((bVar1) || (*(long **)(((unsigned char *)self) + 0x140) == (long *)0x0)) {
    return;
  }
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x140) + 0x310), *(long **)(((unsigned char *)self) + 0x140));
                    /* WARNING: Could not recover jumptable at 0x0083ce6c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x140) + 0x318), *(long **)(((unsigned char *)self) + 0x140));
  return;
}


static lift_fn_register lift_reg_cocos2d_Director_setNextScene(0x73cd6cUL, (void *)static_cast<void (*)(Director *)>(&cocos2d_Director_setNextScene__0x83cd6c));
