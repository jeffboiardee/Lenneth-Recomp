#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// restore @ 0x87b2f8

/* lift_c_cocos2d_RenderState_StateBlock_restore(long) */

void cocos2d_RenderState_StateBlock_restore(long param_1) LIFT_C_LABEL("cocos2d_RenderState_StateBlock_restore");
/* lift_c_cocos2d_RenderState_StateBlock_restore(long) */

void cocos2d_RenderState_StateBlock_restore(long param_1)

{
  undefined *puVar1;
  long lVar2;
  ulong uVar3;
  uint uVar4;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR__defaultState_00bc15e8, 0, 8);
  lVar2 = *(long *)lift_load(&PTR__defaultState_00bc15e8, 0, 8);
  if (lVar2 == 0) {
    __android_log_print(6,"cocos2d-x assert","%s function:%s line:%d",
                        "jni/../../../cocos2d/cocos/./renderer/CCRenderState.cpp","restore",0x144);
    lVar2 = *(long *)puVar1;
  }
  uVar3 = *(ulong *)(lVar2 + 0x48);
  if ((uVar3 | param_1) != param_1) {
    uVar4 = (uint)param_1;
    if (((param_1 & 1U) == 0) && ((uVar3 & 1) != 0)) {
      glEnable(0xbe2);
      lVar2 = *(long *)puVar1;
      *(undefined1 *)(lVar2 + 0x14) = 1;
      uVar3 = *(ulong *)(lVar2 + 0x48) & 0xfffffffe;
      *(ulong *)(lVar2 + 0x48) = uVar3;
    }
    if (((uVar4 >> 1 & 1) == 0) && (((uint)uVar3 >> 1 & 1) != 0)) {
      GL_blendFunc(1,0);
      lVar2 = *(long *)puVar1;
      *(undefined8 *)(lVar2 + 0x18) = lift_load(&DAT_009c93c8, 0, 8);
      uVar3 = *(ulong *)(lVar2 + 0x48) & 0xfffffffd;
      *(ulong *)(lVar2 + 0x48) = uVar3;
    }
    if (((uVar4 >> 2 & 1) == 0) && (((uint)uVar3 >> 2 & 1) != 0)) {
      glDisable(0xb44);
      lVar2 = *(long *)puVar1;
      *(undefined1 *)(lVar2 + 0xc) = 0;
      uVar3 = *(ulong *)(lVar2 + 0x48) & 0xfffffffb;
      *(ulong *)(lVar2 + 0x48) = uVar3;
    }
    if (((uVar4 >> 6 & 1) == 0) && (((uint)uVar3 >> 6 & 1) != 0)) {
      glCullFace(0x405);
      lVar2 = *(long *)puVar1;
      *(undefined4 *)(lVar2 + 0x20) = 0x405;
      uVar3 = *(ulong *)(lVar2 + 0x48) & 0xffffffbf;
      *(ulong *)(lVar2 + 0x48) = uVar3;
    }
    if (((uVar4 >> 0xb & 1) == 0) && (((uint)uVar3 >> 0xb & 1) != 0)) {
      glFrontFace(0x901);
      lVar2 = *(long *)puVar1;
      *(undefined4 *)(lVar2 + 0x24) = 0x901;
      uVar3 = *(ulong *)(lVar2 + 0x48) & 0xfffff7ff;
      *(ulong *)(lVar2 + 0x48) = uVar3;
    }
    if (((uVar4 >> 3 & 1) == 0) && (((uint)uVar3 >> 3 & 1) != 0)) {
      glEnable(0xb71);
      lVar2 = *(long *)puVar1;
      *(undefined1 *)(lVar2 + 0xd) = 1;
      uVar3 = *(ulong *)(lVar2 + 0x48) & 0xfffffff7;
      *(ulong *)(lVar2 + 0x48) = uVar3;
    }
    if (((uVar4 >> 4 & 1) == 0) && (((uint)uVar3 >> 4 & 1) != 0)) {
      glDepthMask(0);
      lVar2 = *(long *)puVar1;
      *(undefined1 *)(lVar2 + 0xe) = 0;
      uVar3 = *(ulong *)(lVar2 + 0x48) & 0xffffffef;
      *(ulong *)(lVar2 + 0x48) = uVar3;
    }
    if (((uVar4 >> 5 & 1) == 0) && (((uint)uVar3 >> 5 & 1) != 0)) {
      glDepthFunc(0x201);
      lVar2 = *(long *)puVar1;
      *(undefined4 *)(lVar2 + 0x10) = 0x201;
      *(ulong *)(lVar2 + 0x48) = *(ulong *)(lVar2 + 0x48) & 0xffffffdf;
    }
  }
  return;
}

static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_restore_77b2f8(0x77b2f8UL, (void *)static_cast<void (*)(long)>(&cocos2d_RenderState_StateBlock_restore));
