#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_00898c08 @ 0x898c08

unsigned long FUN_00898c08(long param_1,undefined8 param_2,ulong *param_3) LIFT_C_LABEL("FUN_00898c08");
unsigned long FUN_00898c08(long param_1,undefined8 param_2,ulong *param_3)

{
  long lVar1;
  int iVar2;
  undefined8 uVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  ulong uVar11;
  byte local_6c [4];
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  iVar2 = lift_icall((void *)(param_1 + 8), *(undefined8 *)(param_1 + 0x38),param_2,local_6c,1);
  if (iVar2 == 1) {
    uVar5 = (ulong)local_6c[0];
LAB_00898c80:
    iVar2 = lift_icall((void *)(param_1 + 8), *(undefined8 *)(param_1 + 0x38),param_2,local_6c,1);
    if (iVar2 == 1) {
      uVar4 = (ulong)local_6c[0] << 8;
      uVar7 = (ulong)local_6c[0];
    }
    else {
      iVar2 = lift_icall((void *)(param_1 + 0x30), *(undefined8 *)(param_1 + 0x38),param_2);
      if (iVar2 != 0) goto LAB_00898e48;
      uVar4 = (ulong)(uint)((int)uVar5 << 8);
      uVar7 = uVar5;
    }
    iVar2 = lift_icall((void *)(param_1 + 8), *(undefined8 *)(param_1 + 0x38),param_2,local_6c,1);
    if (iVar2 == 1) {
      uVar7 = (ulong)local_6c[0];
    }
    else {
      iVar2 = lift_icall((void *)(param_1 + 0x30), *(undefined8 *)(param_1 + 0x38),param_2);
      if (iVar2 != 0) goto LAB_00898e48;
    }
    iVar2 = lift_icall((void *)(param_1 + 8), *(undefined8 *)(param_1 + 0x38),param_2,local_6c,1);
    if (iVar2 == 1) {
      uVar8 = (ulong)local_6c[0];
    }
    else {
      iVar2 = lift_icall((void *)(param_1 + 0x30), *(undefined8 *)(param_1 + 0x38),param_2);
      if (iVar2 != 0) goto LAB_00898e48;
      uVar8 = uVar7;
    }
    iVar2 = lift_icall((void *)(param_1 + 8), *(undefined8 *)(param_1 + 0x38),param_2,local_6c,1);
    if (iVar2 == 1) {
      uVar9 = (ulong)local_6c[0];
    }
    else {
      iVar2 = lift_icall((void *)(param_1 + 0x30), *(undefined8 *)(param_1 + 0x38),param_2);
      if (iVar2 != 0) goto LAB_00898e48;
      uVar9 = uVar8;
    }
    iVar2 = lift_icall((void *)(param_1 + 8), *(undefined8 *)(param_1 + 0x38),param_2,local_6c,1);
    if (iVar2 == 1) {
      uVar10 = (ulong)local_6c[0];
    }
    else {
      iVar2 = lift_icall((void *)(param_1 + 0x30), *(undefined8 *)(param_1 + 0x38),param_2);
      if (iVar2 != 0) goto LAB_00898e48;
      uVar10 = uVar9;
    }
    iVar2 = lift_icall((void *)(param_1 + 8), *(undefined8 *)(param_1 + 0x38),param_2,local_6c,1);
    if (iVar2 == 1) {
      uVar11 = (ulong)local_6c[0];
    }
    else {
      iVar2 = lift_icall((void *)(param_1 + 0x30), *(undefined8 *)(param_1 + 0x38),param_2);
      if (iVar2 != 0) goto LAB_00898e48;
      uVar11 = uVar10;
    }
    iVar2 = lift_icall((void *)(param_1 + 8), *(undefined8 *)(param_1 + 0x38),param_2,local_6c,1);
    if (iVar2 == 1) {
      uVar6 = (ulong)local_6c[0];
    }
    else {
      iVar2 = lift_icall((void *)(param_1 + 0x30), *(undefined8 *)(param_1 + 0x38),param_2);
      uVar6 = uVar11;
      if (iVar2 != 0) goto LAB_00898e48;
    }
    uVar3 = 0;
    uVar5 = uVar5 | uVar4 | uVar7 << 0x10 | uVar8 << 0x18 | uVar9 << 0x20 | uVar10 << 0x28 |
            uVar11 << 0x30 | uVar6 << 0x38;
  }
  else {
    iVar2 = lift_icall((void *)(param_1 + 0x30), *(undefined8 *)(param_1 + 0x38),param_2);
    if (iVar2 == 0) {
      uVar5 = 0;
      goto LAB_00898c80;
    }
LAB_00898e48:
    uVar5 = 0;
    uVar3 = 0xffffffff;
  }
  *param_3 = uVar5;
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar3;
}


static lift_fn_register lift_reg_FUN_00898c08(0x798c08UL, (void *)static_cast<unsigned long (*)(long, undefined8, ulong *)>(&FUN_00898c08));
