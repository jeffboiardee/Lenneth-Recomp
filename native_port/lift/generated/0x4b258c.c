#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// _setEnableVPadCtrl @ 0x4b258c

/* GControlPad__setEnableVPadCtrl(bool) */

void GControlPad__setEnableVPadCtrl(bool param_1)

{
  undefined *puVar1;
  undefined *puVar2;
  int iVar3;
  
  if ((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) {
    iVar3 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc21c0, 0, 8);
    if (iVar3 != 0) {
      puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
      *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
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
      *(undefined **)puVar2 = puVar1;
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
  }
  VirtualPad_setEnablePadCtrl((VirtualPad *)lift_load(&PTR_singleton_00bc21c0, 0, 8),0,param_1);
  return;
}


static lift_fn_register lift_reg_GControlPad__setEnableVPadCtrl(0x3b258cUL, (void *)static_cast<void (*)(bool)>(&GControlPad__setEnableVPadCtrl));
