#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bindNoRestore @ 0x87b4f8

/* cocos2d_RenderState_StateBlock_bindNoRestore() */

void __thiscall cocos2d_RenderState_StateBlock_bindNoRestore(StateBlock *self)

{
  undefined *puVar1;
  ulong uVar2;
  long lVar3;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR__defaultState_00bc15e8, 0, 8);
  if (*(long *)lift_load(&PTR__defaultState_00bc15e8, 0, 8) == 0) {
    __android_log_print(6,"cocos2d-x assert","%s function:%s line:%d",
                        "jni/../../../cocos2d/cocos/./renderer/CCRenderState.cpp","bindNoRestore",
                        0xea);
    uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
  }
  else {
    uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
  }
  if (((uVar2 & 1) != 0) && (((unsigned char *)self)[0x14] != *(unsigned char *)(*(long *)puVar1 + 0x14))) {
    if (((byte *)self)[0x14] == (byte)0x0) {
      glDisable(0xbe2);
    }
    else {
      glEnable();
    }
    *(unsigned char *)(*(long *)puVar1 + 0x14) = ((unsigned char *)self)[0x14];
    uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
  }
  if (((uint)uVar2 >> 1 & 1) != 0) {
    if ((*(uint *)(((unsigned char *)self) + 0x18) != *(uint *)(*(long *)puVar1 + 0x18)) ||
       (*(uint *)(((unsigned char *)self) + 0x1c) != *(uint *)(*(long *)puVar1 + 0x1c))) {
      GL_blendFunc(*(uint *)(((unsigned char *)self) + 0x18),*(uint *)(((unsigned char *)self) + 0x1c));
      lVar3 = *(long *)puVar1;
      *(undefined4 *)(lVar3 + 0x18) = *(undefined4 *)(((unsigned char *)self) + 0x18);
      *(undefined4 *)(lVar3 + 0x1c) = *(undefined4 *)(((unsigned char *)self) + 0x1c);
      uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
    }
  }
  if ((((uint)uVar2 >> 2 & 1) != 0) && (((unsigned char *)self)[0xc] != *(unsigned char *)(*(long *)puVar1 + 0xc))) {
    if (((byte *)self)[0xc] == (byte)0x0) {
      glDisable(0xb44);
    }
    else {
      glEnable();
    }
    *(unsigned char *)(*(long *)puVar1 + 0xc) = ((unsigned char *)self)[0xc];
    uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
  }
  if ((((uint)uVar2 >> 6 & 1) != 0) && (*(int *)(((unsigned char *)self) + 0x20) != *(int *)(*(long *)puVar1 + 0x20)))
  {
    glCullFace();
    *(undefined4 *)(*(long *)puVar1 + 0x20) = *(undefined4 *)(((unsigned char *)self) + 0x20);
    uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
  }
  if ((((uint)uVar2 >> 0xb & 1) != 0) && (*(int *)(((unsigned char *)self) + 0x24) != *(int *)(*(long *)puVar1 + 0x24))
     ) {
    glFrontFace();
    *(undefined4 *)(*(long *)puVar1 + 0x24) = *(undefined4 *)(((unsigned char *)self) + 0x24);
    uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
  }
  if ((((uint)uVar2 >> 3 & 1) != 0) && (((unsigned char *)self)[0xd] != *(unsigned char *)(*(long *)puVar1 + 0xd))) {
    if (((byte *)self)[0xd] == (byte)0x0) {
      glDisable(0xb71);
    }
    else {
      glEnable();
    }
    *(unsigned char *)(*(long *)puVar1 + 0xd) = ((unsigned char *)self)[0xd];
    uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
  }
  if ((((uint)uVar2 >> 4 & 1) != 0) && (((unsigned char *)self)[0xe] != *(unsigned char *)(*(long *)puVar1 + 0xe))) {
    glDepthMask();
    *(unsigned char *)(*(long *)puVar1 + 0xe) = ((unsigned char *)self)[0xe];
    uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
  }
  if (((uint)uVar2 >> 5 & 1) == 0) {
    lVar3 = *(long *)puVar1;
  }
  else {
    lVar3 = *(long *)puVar1;
    if (*(int *)(((unsigned char *)self) + 0x10) != *(int *)(lVar3 + 0x10)) {
      glDepthFunc();
      lVar3 = *(long *)puVar1;
      *(undefined4 *)(lVar3 + 0x10) = *(undefined4 *)(((unsigned char *)self) + 0x10);
      uVar2 = *(ulong *)(((unsigned char *)self) + 0x48);
    }
  }
  *(ulong *)(lVar3 + 0x48) = *(ulong *)(lVar3 + 0x48) | uVar2;
  return;
}


static lift_fn_register lift_reg_cocos2d_RenderState_StateBlock_bindNoRestore(0x77b4f8UL, (void *)static_cast<void (*)(StateBlock *)>(&cocos2d_RenderState_StateBlock_bindNoRestore));
