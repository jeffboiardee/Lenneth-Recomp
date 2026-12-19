#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// padUpdate @ 0x4bb810

/* CommonDialogButtons_padUpdate() */

void __thiscall CommonDialogButtons_padUpdate(CommonDialogButtons *self)

{
  uint uVar1;
  undefined *puVar2;
  undefined *puVar3;
  int iVar4;
  undefined4 uVar5;
  
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar4 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar3 = (decltype(puVar3))lift_load(&PTR_vtable_00bc4a28, 0, 8),
     puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc21c0, 0, 8), iVar4 != 0)) {
    *(undefined4 *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar2 + 0x10) = 0;
    *(undefined2 *)(puVar2 + 0x18) = 0;
    puVar2[0x88] = 0;
    *(undefined4 *)(puVar2 + 0x90) = 0;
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
    *(undefined **)puVar2 = puVar3 + 0x10;
    *(undefined8 *)(puVar2 + 8) = 0;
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
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),lift_load(&PTR_singleton_00bc21c0, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
  }
  uVar1 = *(uint *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x14);
  *(unsigned char *)((char *)((unsigned char *)self) + 0xb0) = 0x0;
  if ((uVar1 >> 0xc & 1) == 0) {
    *(undefined4 *)(((unsigned char *)self) + 0x28) = 0;
  }
  else {
    if ((*(long *)(((unsigned char *)self) + 0x18) != *(long *)(((unsigned char *)self) + 0x10)) && (*(int *)(((unsigned char *)self) + 0xac) == -1))
    goto LAB_004bba18;
    *(int *)(((unsigned char *)self) + 0x28) = *(int *)(((unsigned char *)self) + 0x28) + 1;
  }
  if ((uVar1 >> 0xd & 1) == 0) {
    *(undefined4 *)(((unsigned char *)self) + 0x2c) = 0;
  }
  else {
    if ((*(long *)(((unsigned char *)self) + 0x18) - *(long *)(((unsigned char *)self) + 0x10) != 0) && (*(int *)(((unsigned char *)self) + 0xac) == -1))
    goto LAB_004bba18;
    if (*(int *)(((unsigned char *)self) + 0x2c) == 0) {
      uVar5 = (undefined4)((long)*(int *)(((unsigned char *)self) + 0xac) + 1U);
      if ((ulong)(*(long *)(((unsigned char *)self) + 0x18) - *(long *)(((unsigned char *)self) + 0x10) >> 5) <=
          (long)*(int *)(((unsigned char *)self) + 0xac) + 1U) {
        uVar5 = 0;
      }
      *(undefined4 *)(((unsigned char *)self) + 0xac) = uVar5;
    }
    *(int *)(((unsigned char *)self) + 0x2c) = *(int *)(((unsigned char *)self) + 0x2c) + 1;
  }
  if ((uVar1 >> 0xe & 1) == 0) {
    *(undefined4 *)(((unsigned char *)self) + 0x30) = 0;
    if ((uVar1 >> 0xf & 1) == 0) goto LAB_004bb858;
LAB_004bb918:
    if ((*(long *)(((unsigned char *)self) + 0x18) - *(long *)(((unsigned char *)self) + 0x10) != 0) && (*(int *)(((unsigned char *)self) + 0xac) == -1))
    goto LAB_004bba18;
    if ((*(int *)(((unsigned char *)self) + 0x34) == 0) &&
       (iVar4 = *(int *)(((unsigned char *)self) + 0xac), *(int *)(((unsigned char *)self) + 0xac) = iVar4 + -1, iVar4 < 1)) {
      *(int *)(((unsigned char *)self) + 0xac) =
           (int)((ulong)(*(long *)(((unsigned char *)self) + 0x18) - *(long *)(((unsigned char *)self) + 0x10)) >> 5) + -1;
    }
    *(int *)(((unsigned char *)self) + 0x34) = *(int *)(((unsigned char *)self) + 0x34) + 1;
    if ((uVar1 >> 4 & 1) != 0) goto LAB_004bb964;
LAB_004bb860:
    *(undefined4 *)(((unsigned char *)self) + 0x38) = 0;
  }
  else {
    if ((*(long *)(((unsigned char *)self) + 0x18) != *(long *)(((unsigned char *)self) + 0x10)) && (*(int *)(((unsigned char *)self) + 0xac) == -1))
    goto LAB_004bba18;
    *(int *)(((unsigned char *)self) + 0x30) = *(int *)(((unsigned char *)self) + 0x30) + 1;
    if ((uVar1 >> 0xf & 1) != 0) goto LAB_004bb918;
LAB_004bb858:
    *(undefined4 *)(((unsigned char *)self) + 0x34) = 0;
    if ((uVar1 >> 4 & 1) == 0) goto LAB_004bb860;
LAB_004bb964:
    if ((*(long *)(((unsigned char *)self) + 0x18) != *(long *)(((unsigned char *)self) + 0x10)) && (*(int *)(((unsigned char *)self) + 0xac) == -1))
    goto LAB_004bba18;
    *(int *)(((unsigned char *)self) + 0x38) = *(int *)(((unsigned char *)self) + 0x38) + 1;
  }
  if ((uVar1 >> 5 & 1) == 0) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0xb1) = 0x0;
    *(undefined4 *)(((unsigned char *)self) + 0x3c) = 0;
    if ((uVar1 >> 6 & 1) == 0) goto LAB_004bb874;
LAB_004bb9c8:
    if ((*(long *)(((unsigned char *)self) + 0x18) != *(long *)(((unsigned char *)self) + 0x10)) && (*(int *)(((unsigned char *)self) + 0xac) == -1))
    goto LAB_004bba18;
    *(int *)(((unsigned char *)self) + 0x40) = *(int *)(((unsigned char *)self) + 0x40) + 1;
  }
  else {
    if ((*(long *)(((unsigned char *)self) + 0x18) != *(long *)(((unsigned char *)self) + 0x10)) && (*(int *)(((unsigned char *)self) + 0xac) == -1)) {
      *(undefined4 *)(((unsigned char *)self) + 0xac) = 0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0xb1) = 0x1;
      return;
    }
    if ((*(int *)(((unsigned char *)self) + 0x3c) == 0) && (((unsigned char *)self)[0xb1] == (unsigned char)0x0)) {
      *(unsigned char *)((char *)((unsigned char *)self) + 0xb0) = 0x1;
    }
    *(int *)(((unsigned char *)self) + 0x3c) = *(int *)(((unsigned char *)self) + 0x3c) + 1;
    if ((uVar1 >> 6 & 1) != 0) goto LAB_004bb9c8;
LAB_004bb874:
    *(undefined4 *)(((unsigned char *)self) + 0x40) = 0;
  }
  if ((uVar1 >> 7 & 1) == 0) {
    *(undefined4 *)(((unsigned char *)self) + 0x44) = 0;
    return;
  }
  if ((*(long *)(((unsigned char *)self) + 0x18) == *(long *)(((unsigned char *)self) + 0x10)) || (*(int *)(((unsigned char *)self) + 0xac) != -1)) {
    *(int *)(((unsigned char *)self) + 0x44) = *(int *)(((unsigned char *)self) + 0x44) + 1;
    return;
  }
LAB_004bba18:
  *(undefined4 *)(((unsigned char *)self) + 0xac) = 0;
  return;
}


static lift_fn_register lift_reg_CommonDialogButtons_padUpdate(0x3bb810UL, (void *)static_cast<void (*)(CommonDialogButtons *)>(&CommonDialogButtons_padUpdate));
