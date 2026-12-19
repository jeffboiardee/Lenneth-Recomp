#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuMakerLogo @ 0x42f8b4

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* CMenuMakerLogo_CMenuMakerLogo() */

void __thiscall CMenuMakerLogo_CMenuMakerLogo(CMenuMakerLogo *self)

{
  undefined8 uVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  int iVar5;
  
  *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3f800000;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4e) = 0x1;
  *(undefined2 *)(((unsigned char *)self) + 0x4c) = 0;
  *(undefined4 *)(((unsigned char *)self) + 100) = 0;
  puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc5f88, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009dd340, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x5c) = lift_load(&_UNK_009dd348, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar1;
  *(undefined **)self = puVar3 + 0x10;
  *(undefined4 *)(((unsigned char *)self) + 8) = 2;
                    /* try { // try from 0042f904 to 0042f95b has its CatchHandler @ 0042fb2c */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDTitle_Logo");
  *(undefined4 *)(((unsigned char *)self) + 0xac) = 0;
  puVar4 = (decltype(puVar4))lift_load(&PTR_vtable_00bc4a28, 0, 8);
  puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc2ca8, 0, 8);
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar5 != 0)) {
    *(undefined **)lift_load(&PTR_singleton_00bc21c0, 0, 8) = puVar4 + 0x10;
    *(undefined4 *)(puVar2 + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar2 + 8) = 0;
    *(undefined8 *)(puVar2 + 0x10) = 0;
    *(undefined2 *)(puVar2 + 0x18) = 0;
    *(undefined8 *)(puVar2 + 0x26) = 0;
    *(undefined8 *)(puVar2 + 0x1e) = 0;
    *(undefined8 *)(puVar2 + 0x36) = 0;
    *(undefined8 *)(puVar2 + 0x2e) = 0;
    *(undefined8 *)(puVar2 + 0x46) = 0;
    *(undefined8 *)(puVar2 + 0x3e) = 0;
    *(undefined4 *)(puVar2 + 0x4d) = 0;
    *(undefined8 *)(puVar2 + 0x60) = 0;
    *(undefined8 *)(puVar2 + 0x58) = 0;
    *(undefined8 *)(puVar2 + 0x70) = 0;
    *(undefined8 *)(puVar2 + 0x68) = 0;
    *(undefined8 *)(puVar2 + 0x80) = 0;
    *(undefined8 *)(puVar2 + 0x78) = 0;
    puVar2[0x88] = 0;
    *(undefined4 *)(puVar2 + 0x90) = 0;
    *(undefined8 *)(puVar2 + 0xb0) = 0;
    *(undefined8 *)(puVar2 + 0xa8) = 0;
    *(undefined8 *)(puVar2 + 0xc0) = 0;
    *(undefined8 *)(puVar2 + 0xb8) = 0;
    *(undefined8 *)(puVar2 + 0xd0) = 0;
    *(undefined8 *)(puVar2 + 200) = 0;
    *(undefined8 *)(puVar2 + 0xe0) = 0;
    *(undefined8 *)(puVar2 + 0xd8) = 0;
    *(undefined8 *)(puVar2 + 0xeb) = 0;
    *(undefined8 *)(puVar2 + 0xe3) = 0;
    *(undefined8 *)(puVar2 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar2 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar2 + 0x100) = 0;
    *(undefined8 *)(puVar2 + 0xf8) = 0;
    *(undefined8 *)(puVar2 + 0x14c) = 0;
    *(undefined8 *)(puVar2 + 0x144) = 0;
    *(undefined8 *)(puVar2 + 0x130) = 0;
    *(undefined8 *)(puVar2 + 0x128) = 0;
    *(undefined8 *)(puVar2 + 0x140) = 0;
    *(undefined8 *)(puVar2 + 0x138) = 0;
    *(undefined8 *)(puVar2 + 0x110) = 0;
    *(undefined8 *)(puVar2 + 0x108) = 0;
    *(undefined8 *)(puVar2 + 0x120) = 0;
    *(undefined8 *)(puVar2 + 0x118) = 0;
    *(undefined8 *)(puVar2 + 0x154) = 0xc;
    puVar2[0x15c] = 0;
    *(undefined4 *)(puVar2 + 0x15d) = 0x101;
    *(undefined8 *)(puVar2 + 0x164) = 0;
    *(undefined8 *)(puVar2 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),puVar2,&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
  }
  puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc21c0, 0, 8);
  VirtualPad_setEnablePadCtrl((VirtualPad *)lift_load(&PTR_singleton_00bc21c0, 0, 8),0,false);
  if (((*puVar3 & 1) == 0) && (iVar5 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), iVar5 != 0)) {
    *(undefined4 *)(puVar2 + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar2 + 8) = 0;
    *(undefined8 *)(puVar2 + 0x10) = 0;
    *(undefined2 *)(puVar2 + 0x18) = 0;
    puVar2[0x88] = 0;
    *(undefined4 *)(puVar2 + 0x90) = 0;
    *(undefined **)puVar2 = puVar4 + 0x10;
    *(undefined8 *)(puVar2 + 0x26) = 0;
    *(undefined8 *)(puVar2 + 0x1e) = 0;
    *(undefined8 *)(puVar2 + 0x36) = 0;
    *(undefined8 *)(puVar2 + 0x2e) = 0;
    *(undefined8 *)(puVar2 + 0x46) = 0;
    *(undefined8 *)(puVar2 + 0x3e) = 0;
    *(undefined4 *)(puVar2 + 0x4d) = 0;
    *(undefined8 *)(puVar2 + 0x60) = 0;
    *(undefined8 *)(puVar2 + 0x58) = 0;
    *(undefined8 *)(puVar2 + 0x70) = 0;
    *(undefined8 *)(puVar2 + 0x68) = 0;
    *(undefined8 *)(puVar2 + 0x80) = 0;
    *(undefined8 *)(puVar2 + 0x78) = 0;
    *(undefined8 *)(puVar2 + 0xb0) = 0;
    *(undefined8 *)(puVar2 + 0xa8) = 0;
    *(undefined8 *)(puVar2 + 0xc0) = 0;
    *(undefined8 *)(puVar2 + 0xb8) = 0;
    *(undefined8 *)(puVar2 + 0xd0) = 0;
    *(undefined8 *)(puVar2 + 200) = 0;
    *(undefined8 *)(puVar2 + 0xe0) = 0;
    *(undefined8 *)(puVar2 + 0xd8) = 0;
    *(undefined8 *)(puVar2 + 0xeb) = 0;
    *(undefined8 *)(puVar2 + 0xe3) = 0;
    *(undefined8 *)(puVar2 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar2 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar2 + 0x100) = 0;
    *(undefined8 *)(puVar2 + 0xf8) = 0;
    *(undefined8 *)(puVar2 + 0x14c) = 0;
    *(undefined8 *)(puVar2 + 0x144) = 0;
    *(undefined8 *)(puVar2 + 0x130) = 0;
    *(undefined8 *)(puVar2 + 0x128) = 0;
    *(undefined8 *)(puVar2 + 0x140) = 0;
    *(undefined8 *)(puVar2 + 0x138) = 0;
    *(undefined8 *)(puVar2 + 0x110) = 0;
    *(undefined8 *)(puVar2 + 0x108) = 0;
    *(undefined8 *)(puVar2 + 0x120) = 0;
    *(undefined8 *)(puVar2 + 0x118) = 0;
    *(undefined8 *)(puVar2 + 0x154) = 0xc;
    puVar2[0x15c] = 0;
    *(undefined4 *)(puVar2 + 0x15d) = 0x101;
    *(undefined8 *)(puVar2 + 0x164) = 0;
    *(undefined8 *)(puVar2 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),puVar2,&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
  }
  VirtualPad_setDispCtrl((VirtualPad *)lift_load(&PTR_singleton_00bc21c0, 0, 8),false);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 0xa8) = 0;
  return;
}


static lift_fn_register lift_reg_CMenuMakerLogo_CMenuMakerLogo(0x32f8b4UL, (void *)static_cast<void (*)(CMenuMakerLogo *)>(&CMenuMakerLogo_CMenuMakerLogo));
