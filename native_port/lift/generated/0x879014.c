#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~GLProgramStateCache @ 0x879014

/* cocos2d_GLProgramStateCache_dtor() */

void __thiscall cocos2d_GLProgramStateCache_dtor(GLProgramStateCache *self)

{
  undefined8 *puVar1;
  long lVar2;
  long lVar3;
  long *plVar4;
  void *pvVar5;
  
  for (plVar4 = (long *)(*(long **)(((unsigned char *)self) + 0x10)); plVar4 != (long *)0x0; plVar4 = (long *)*plVar4) {
                    /* try { // try from 00879030 to 00879033 has its CatchHandler @ 00879094 */
    cocos2d_Ref_release((Ref *)plVar4[3]);
  }
  if (*(long *)(((unsigned char *)self) + 0x18) != 0) {
    puVar1 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0x10));
    while (puVar1 != (void *)0x0) {
      pvVar5 = (void *)*puVar1;
      lift_delete(puVar1);
      puVar1 = (undefined8 *)(pvVar5);
    }
    lVar2 = *(long *)(((unsigned char *)self) + 8);
    *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
    if (lVar2 != 0) {
      lVar3 = 0;
      do {
        *(undefined8 *)(*(long *)((unsigned char *)self) + lVar3 * 8) = 0;
        lVar3 = lVar3 + 1;
      } while (lVar2 != lVar3);
    }
    *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  }
  Map<cocos2d::GLProgram*,cocos2d::GLProgramState*>::~Map
            ((Map<cocos2d::GLProgram*,cocos2d::GLProgramState*> *)self);
  return;
}

static lift_fn_register lift_reg_cocos2d_GLProgramStateCache_dtor_779014(0x779014UL, (void *)static_cast<void (*)(GLProgramStateCache *)>(&cocos2d_GLProgramStateCache_dtor));
