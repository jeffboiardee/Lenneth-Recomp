#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x3ed680

/* CJoyPad_Action() */

void __thiscall CJoyPad_Action(CJoyPad *self)

{
  undefined *puVar1;
  byte bVar2;
  char cVar3;
  long lVar4;
  undefined8 uVar5;
  undefined *puVar6;
  int iVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  undefined8 local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  undefined8 uStack_58;
  undefined8 local_50;
  int local_48;
  int local_44;
  int iStack_40;
  undefined8 uStack_3c;
  long local_28;
  
  lVar4 = tpidr_el0;
  local_28 = *(long *)(lVar4 + 0x28);
  uStack_3c = 0;
  iStack_40 = 0;
  uStack_58 = 0;
  local_60 = 0;
  local_48 = 0;
  local_44 = 0;
  local_50 = 0;
  uStack_68 = 0;
  local_70 = 0;
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
  }
  if ((bVar2 >> 4 & 1) != 0) {
    (*(uint32_t *)((char *)&local_70 + 4)) = (int)((ulong)local_70 >> 0x20);
    local_70 = CONCAT44((*(uint32_t *)((char *)&local_70 + 4)),(int)local_70 + 1);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
  }
  if ((bVar2 >> 6 & 1) != 0) {
    (*(uint32_t *)((char *)&uStack_68 + 4)) = (int)((ulong)uStack_68 >> 0x20);
    uStack_68 = CONCAT44((*(uint32_t *)((char *)&uStack_68 + 4)),(int)uStack_68 + 1);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    cVar3 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
    uVar5 = uStack_68;
  }
  else {
    cVar3 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
    uVar5 = uStack_68;
  }
  uStack_68 = uVar5;
  if (cVar3 < '\0') {
    (*(uint32_t *)((char *)&uStack_68 + 4)) = (int)((ulong)uVar5 >> 0x20);
    (*(uint32_t *)((char *)&uStack_68 + 0)) = (int)uVar5;
    uStack_68 = CONCAT44((*(uint32_t *)((char *)&uStack_68 + 4)) + 1,(int)uStack_68);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
    uVar5 = local_70;
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
    uVar5 = local_70;
  }
  local_70 = uVar5;
  if ((bVar2 >> 5 & 1) != 0) {
    (*(uint32_t *)((char *)&local_70 + 4)) = (int)((ulong)uVar5 >> 0x20);
    (*(uint32_t *)((char *)&local_70 + 0)) = (int)uVar5;
    local_70 = CONCAT44((*(uint32_t *)((char *)&local_70 + 4)) + 1,(int)local_70);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  if ((bVar2 >> 4 & 1) != 0) {
    (*(uint32_t *)((char *)&local_60 + 4)) = (int)((ulong)local_60 >> 0x20);
    local_60 = CONCAT44((*(uint32_t *)((char *)&local_60 + 4)),(int)local_60 + 1);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  if ((bVar2 >> 6 & 1) != 0) {
    (*(uint32_t *)((char *)&uStack_58 + 4)) = (int)((ulong)uStack_58 >> 0x20);
    uStack_58 = CONCAT44((*(uint32_t *)((char *)&uStack_58 + 4)),(int)uStack_58 + 1);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    cVar3 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
    uVar5 = uStack_58;
  }
  else {
    cVar3 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
    uVar5 = uStack_58;
  }
  uStack_58 = uVar5;
  if (cVar3 < '\0') {
    (*(uint32_t *)((char *)&uStack_58 + 4)) = (int)((ulong)uVar5 >> 0x20);
    (*(uint32_t *)((char *)&uStack_58 + 0)) = (int)uVar5;
    uStack_58 = CONCAT44((*(uint32_t *)((char *)&uStack_58 + 4)) + 1,(int)uStack_58);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
    uVar5 = local_60;
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
    uVar5 = local_60;
  }
  local_60 = uVar5;
  if ((bVar2 >> 5 & 1) != 0) {
    (*(uint32_t *)((char *)&local_60 + 4)) = (int)((ulong)uVar5 >> 0x20);
    (*(uint32_t *)((char *)&local_60 + 0)) = (int)uVar5;
    local_60 = CONCAT44((*(uint32_t *)((char *)&local_60 + 4)) + 1,(int)local_60);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  if ((bVar2 >> 2 & 1) != 0) {
    (*(uint32_t *)((char *)&local_50 + 4)) = (int)((ulong)local_50 >> 0x20);
    local_50 = CONCAT44((*(uint32_t *)((char *)&local_50 + 4)),(int)local_50 + 1);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
    uVar5 = local_50;
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
    uVar5 = local_50;
  }
  local_50 = uVar5;
  if ((bVar2 >> 3 & 1) != 0) {
    (*(uint32_t *)((char *)&local_50 + 4)) = (int)((ulong)uVar5 >> 0x20);
    (*(uint32_t *)((char *)&local_50 + 0)) = (int)uVar5;
    local_50 = CONCAT44((*(uint32_t *)((char *)&local_50 + 4)) + 1,(int)local_50);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  if ((bVar2 & 1) != 0) {
    local_48 = local_48 + 1;
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x14];
  }
  if ((bVar2 >> 1 & 1) != 0) {
    local_44 = local_44 + 1;
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
  }
  if ((bVar2 >> 3 & 1) != 0) {
    iStack_40 = iStack_40 + 1;
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar6 = (decltype(puVar6))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar7 != 0)) {
    puVar1 = (*(unsigned char **)&PTR_vtable_00bc4a28) + 0x10;
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar6 + 8) = 0;
    *(undefined8 *)(puVar6 + 0x10) = 0;
    *(undefined2 *)(puVar6 + 0x18) = 0;
    puVar6[0x88] = 0;
    *(undefined4 *)(puVar6 + 0x90) = 0;
    *(undefined **)puVar6 = puVar1;
    *(undefined8 *)(puVar6 + 0x26) = 0;
    *(undefined8 *)(puVar6 + 0x1e) = 0;
    *(undefined8 *)(puVar6 + 0x36) = 0;
    *(undefined8 *)(puVar6 + 0x2e) = 0;
    *(undefined8 *)(puVar6 + 0x46) = 0;
    *(undefined8 *)(puVar6 + 0x3e) = 0;
    *(undefined4 *)(puVar6 + 0x4d) = 0;
    *(undefined8 *)(puVar6 + 0x60) = 0;
    *(undefined8 *)(puVar6 + 0x58) = 0;
    *(undefined8 *)(puVar6 + 0x70) = 0;
    *(undefined8 *)(puVar6 + 0x68) = 0;
    *(undefined8 *)(puVar6 + 0x80) = 0;
    *(undefined8 *)(puVar6 + 0x78) = 0;
    *(undefined8 *)(puVar6 + 0xb0) = 0;
    *(undefined8 *)(puVar6 + 0xa8) = 0;
    *(undefined8 *)(puVar6 + 0xc0) = 0;
    *(undefined8 *)(puVar6 + 0xb8) = 0;
    *(undefined8 *)(puVar6 + 0xd0) = 0;
    *(undefined8 *)(puVar6 + 200) = 0;
    *(undefined8 *)(puVar6 + 0xe0) = 0;
    *(undefined8 *)(puVar6 + 0xd8) = 0;
    *(undefined8 *)(puVar6 + 0xeb) = 0;
    *(undefined8 *)(puVar6 + 0xe3) = 0;
    *(undefined8 *)(puVar6 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar6 + 0x100) = 0;
    *(undefined8 *)(puVar6 + 0xf8) = 0;
    *(undefined8 *)(puVar6 + 0x14c) = 0;
    *(undefined8 *)(puVar6 + 0x144) = 0;
    *(undefined8 *)(puVar6 + 0x130) = 0;
    *(undefined8 *)(puVar6 + 0x128) = 0;
    *(undefined8 *)(puVar6 + 0x140) = 0;
    *(undefined8 *)(puVar6 + 0x138) = 0;
    *(undefined8 *)(puVar6 + 0x110) = 0;
    *(undefined8 *)(puVar6 + 0x108) = 0;
    *(undefined8 *)(puVar6 + 0x120) = 0;
    *(undefined8 *)(puVar6 + 0x118) = 0;
    *(undefined8 *)(puVar6 + 0x154) = 0xc;
    puVar6[0x15c] = 0;
    *(undefined4 *)(puVar6 + 0x15d) = 0x101;
    *(undefined8 *)(puVar6 + 0x164) = 0;
    *(undefined8 *)(puVar6 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
  }
  else {
    bVar2 = (*(unsigned char **)&PTR_singleton_00bc21c0)[0x15];
  }
  if ((bVar2 & 1) != 0) {
    (*(uint32_t *)((char *)&uStack_3c + 4)) = (int)((ulong)uStack_3c >> 0x20);
    uStack_3c = CONCAT44((*(uint32_t *)((char *)&uStack_3c + 4)),(int)uStack_3c + 1);
  }
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc38c0, 0, 8) & 1) == 0) &&
     (iVar7 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc38c0, 0, 8)), iVar7 != 0)) {
                    /* try { // try from 003ee814 to 003ee81f has its CatchHandler @ 003ee850 */
    fine_lib_Lib_MultiInput_Lib_MultiInput((Lib_MultiInput *)lift_load(&PTR_singleton_00bc2628, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__Lib_MultiInput_00bc4b18, 0, 8),lift_load(&PTR_singleton_00bc2628, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc38c0, 0, 8));
  }
  puVar6 = (decltype(puVar6))lift_load(&PTR_s_pInstance_00bbfe18, 0, 8);
  if ((*(unsigned char **)&PTR_singleton_00bc2628)[0x104] != '\0') {
    uStack_3c = CONCAT44((*(uint32_t *)((char *)&uStack_3c + 4)) + 1,(int)uStack_3c);
  }
  lVar8 = 0;
  cVar3 = (*(unsigned char **)lift_load(&PTR_s_instance_00bc0fd0, 0, 8))[0x7c];
  if ((int)local_70 != 0) goto LAB_003ed8bc;
  do {
    lVar9 = lVar8;
    if (*(int *)(((unsigned char *)self) + lVar8) < 1) {
      *(undefined4 *)(((unsigned char *)self) + lVar8) = 0;
    }
    else {
      *(undefined4 *)(((unsigned char *)self) + lVar8) = 0xffffffff;
    }
    while( true ) {
      lVar8 = lVar9 + 4;
      if (lVar8 == 0x3c) {
        if (*(long *)(lVar4 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
          __stack_chk_fail();
        }
        return;
      }
      if (*(int *)((long)&local_70 + lVar9 + 4) == 0) break;
LAB_003ed8bc:
      lVar9 = *(long *)puVar6;
      *(int *)(lVar9 + lVar8) = *(int *)(lVar9 + lVar8) + 1;
      lVar10 = *(long *)puVar6;
      iVar7 = *(int *)(lVar10 + lVar8);
      lVar9 = lVar8;
      if (cVar3 == '\0') {
        if ((iVar7 == 0x12) || (iVar7 == 0xc)) {
          *(int *)(lVar10 + lVar8) = iVar7 + -1;
        }
      }
      else if (0x11 < iVar7) {
        *(undefined4 *)(lVar10 + lVar8) = 0xc;
      }
    }
  } while( true );
}


static lift_fn_register lift_reg_CJoyPad_Action(0x2ed680UL, (void *)static_cast<void (*)(CJoyPad *)>(&CJoyPad_Action));
