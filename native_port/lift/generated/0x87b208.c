#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bind @ 0x87b208

/* cocos2d_RenderState_bind(cocos2d::Pass*) */

void __thiscall cocos2d_RenderState_bind__0x87b208(RenderState *self,Pass *param_1)

{
  uint uVar1;
  Texture2D *this_00;
  ulong uVar2;
  long lVar3;
  RenderState *pRVar4;
  RenderState *pRVar5;
  RenderState *pRVar6;
  
  if (param_1 == (Pass *)0x0) {
    __android_log_print(6,"cocos2d-x assert","%s function:%s line:%d",
                        "jni/../../../cocos2d/cocos/./renderer/CCRenderState.cpp",&DAT_00a46611,0x67
                       );
    this_00 = (Texture2D *)(*(Texture2D **)(((unsigned char *)self) + 0x40));
  }
  else {
    this_00 = (Texture2D *)(*(Texture2D **)(((unsigned char *)self) + 0x40));
  }
  if (this_00 != (Texture2D *)0x0) {
    uVar1 = (decltype(uVar1))cocos2d_Texture2D_getName(this_00);
    cocos2d_GL_bindTexture2D(uVar1);
  }
  if (*(long *)(((unsigned char *)self) + 0x18) == 0) {
    uVar2 = 0;
    lVar3 = *(long *)(((unsigned char *)self) + 0x20);
  }
  else {
    uVar2 = *(ulong *)(*(long *)(((unsigned char *)self) + 0x18) + 0x48);
    lVar3 = *(long *)(((unsigned char *)self) + 0x20);
  }
  if (lVar3 == 0) {
    StateBlock_restore(uVar2);
  }
  else {
    do {
      if (*(long *)(lVar3 + 0x18) != 0) {
        uVar2 = *(ulong *)(*(long *)(lVar3 + 0x18) + 0x48) | uVar2;
      }
      lVar3 = *(long *)(lVar3 + 0x20);
    } while (lVar3 != 0);
    StateBlock_restore(uVar2);
    if (self == (RenderState *)0x0) {
      return;
    }
  }
  pRVar6 = (RenderState *)0x0;
  do {
    pRVar5 = (RenderState *)(self);
    do {
      pRVar4 = (RenderState *)(pRVar5);
      if (pRVar4 == (RenderState *)0x0) {
        return;
      }
      pRVar5 = (RenderState *)(*(RenderState **)(((unsigned char *)pRVar4) + 0x20));
    } while ((pRVar5 != pRVar6) && (pRVar5 != (RenderState *)0x0));
    if (*(StateBlock **)(((unsigned char *)pRVar4) + 0x18) != (StateBlock *)0x0) {
      StateBlock_bindNoRestore(*(StateBlock **)(((unsigned char *)pRVar4) + 0x18));
    }
    pRVar6 = (RenderState *)(pRVar4);
  } while (pRVar4 != self);
  return;
}


static lift_fn_register lift_reg_cocos2d_RenderState_bind(0x77b208UL, (void *)static_cast<void (*)(RenderState *, Pass *)>(&cocos2d_RenderState_bind__0x87b208));
