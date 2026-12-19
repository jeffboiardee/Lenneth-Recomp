#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SsEffectNode @ 0x40c7cc

/* ss_SsEffectNode_SsEffectNode() */

void __thiscall ss_SsEffectNode_SsEffectNode(SsEffectNode *self)

{
  undefined *puVar1;
  undefined *puVar2;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc4248, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc1fc8, 0, 8);
  *(undefined **)self = puVar2 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined **)(((unsigned char *)self) + 0x38) = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x30) = 0xffffffff;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
                    /* try { // try from 0040c82c to 0040c82f has its CatchHandler @ 0040c860 */
  cocos2d_Rect_Rect((Rect *)(((unsigned char *)self) + 0x70));
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x98) = 0xffffffff;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xe8) = 0xffffffff;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectNode_SsEffectNode(0x30c7ccUL, (void *)static_cast<void (*)(SsEffectNode *)>(&ss_SsEffectNode_SsEffectNode));
