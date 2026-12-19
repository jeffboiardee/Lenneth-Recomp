#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x3ecf7c

/* CCursor_Action() */

void CCursor_Action(void)

{
  byte bVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  bool bVar6;
  undefined4 uVar7;
  int iVar8;
  undefined2 *puVar9;
  long lVar10;
  CJoyPad *self;
  bool bVar11;
  int *piVar12;
  undefined1 uVar13;
  byte bVar14;
  uint uVar15;
  long lVar16;
  char *pcVar17;
  bool bVar18;
  int iVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc38c0, 0, 8);
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc38c0, 0, 8) & 1) == 0) &&
     (iVar8 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc38c0, 0, 8)), iVar8 != 0)) {
                    /* try { // try from 003ed3dc to 003ed3e7 has its CatchHandler @ 003ed640 */
    fine_lib_Lib_MultiInput_Lib_MultiInput((Lib_MultiInput *)lift_load(&PTR_singleton_00bc2628, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__Lib_MultiInput_00bc4b18, 0, 8),lift_load(&PTR_singleton_00bc2628, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc38c0, 0, 8));
  }
  puVar5 = (decltype(puVar5))lift_load(&PTR_singleton_00bc2628, 0, 8);
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc1f68, 0, 8);
  fVar24 = **(float **)((*(unsigned char **)&PTR_singleton_00bc2628) + 0x38);
  fVar23 = (*(float **)((*(unsigned char **)&PTR_singleton_00bc2628) + 0x38))[1];
  if (*(long *)lift_load(&PTR_s_pInstance_00bc1f68, 0, 8) == 0) {
    puVar9 = (undefined2 *)(lift_new(0x74));
    *puVar9 = 0;
    *(undefined1 *)(puVar9 + 1) = 0;
    *(undefined1 *)(puVar9 + 0x38) = 0;
    *(undefined8 *)(puVar9 + 2) = 0;
    *(undefined8 *)((long)puVar9 + 9) = 0;
    *(undefined8 *)(puVar9 + 0xe) = 0;
    *(undefined8 *)(puVar9 + 10) = 0;
    *(undefined8 *)(puVar9 + 0x16) = 0;
    *(undefined8 *)(puVar9 + 0x12) = 0;
    *(undefined8 *)(puVar9 + 0x1e) = 0;
    *(undefined8 *)(puVar9 + 0x1a) = 0;
    *(undefined8 *)((long)puVar9 + 0x47) = 0;
    *(undefined8 *)((long)puVar9 + 0x3f) = 0;
    *(undefined8 *)(puVar9 + 0x2c) = 0;
    *(undefined8 *)(puVar9 + 0x28) = 0;
    *(undefined8 *)(puVar9 + 0x34) = 0;
    *(undefined8 *)(puVar9 + 0x30) = 0;
    *(undefined2 **)puVar4 = puVar9;
  }
  if (((*puVar2 & 1) == 0) && (iVar8 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc38c0, 0, 8)), iVar8 != 0)) {
                    /* try { // try from 003ed424 to 003ed42f has its CatchHandler @ 003ed63c */
    fine_lib_Lib_MultiInput_Lib_MultiInput((Lib_MultiInput *)lift_load(&PTR_singleton_00bc2628, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__Lib_MultiInput_00bc4b18, 0, 8),lift_load(&PTR_singleton_00bc2628, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc38c0, 0, 8));
  }
  piVar12 = (int *)(*(int **)(puVar5 + 0x20));
  if ((((*piVar12 == 0) && (piVar12[1] == 0)) && (piVar12[2] == 0)) &&
     ((piVar12[3] == 0 && (piVar12[4] == 0)))) {
    uVar13 = 0;
    bVar6 = false;
    iVar8 = *(int *)(*(long *)puVar4 + 4);
    *(undefined4 *)(*(long *)puVar4 + 4) = 0;
    bVar11 = 0 < iVar8;
  }
  else {
    bVar11 = false;
    iVar8 = *(int *)(*(long *)puVar4 + 4);
    bVar6 = iVar8 == 0;
    *(int *)(*(long *)puVar4 + 4) = iVar8 + 1;
    uVar13 = 1;
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc03a0, 0, 8);
  fVar20 = *(float *)lift_load(&PTR_s_gameViewScale_00bc59c0, 0, 8);
  fVar21 = *(float *)lift_load(&PTR_s_gameViewOffsetX_00bc2450, 0, 8);
  fVar22 = *(float *)lift_load(&PTR_s_gameViewOffsetYForRev_00bc0da8, 0, 8);
  if (fVar20 <= 0.0) {
    fVar20 = 1.0;
  }
  if ((fVar24 == 0.0) && (fVar23 == 0.0)) {
    lVar16 = *(long *)puVar4;
  }
  else {
    lVar16 = *(long *)puVar4;
    iVar8 = (int)fVar24;
    *(int *)(lVar16 + 8) = iVar8;
    fVar24 = *(float *)(puVar3 + 0xc);
    *(int *)(lVar16 + 8) = (int)(((float)iVar8 - fVar21) / fVar20);
    *(int *)(lVar16 + 0xc) = (int)(((float)(int)((fVar24 + -1.0) - fVar23) - fVar22) / fVar20);
  }
  *(bool *)lVar16 = bVar6;
  *(bool *)(*(long *)puVar4 + 1) = bVar11;
  *(undefined1 *)(*(long *)puVar4 + 2) = uVar13;
  if (((*puVar2 & 1) == 0) && (iVar8 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc38c0, 0, 8)), iVar8 != 0)) {
                    /* try { // try from 003ed46c to 003ed477 has its CatchHandler @ 003ed638 */
    fine_lib_Lib_MultiInput_Lib_MultiInput((Lib_MultiInput *)lift_load(&PTR_singleton_00bc2628, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__Lib_MultiInput_00bc4b18, 0, 8),lift_load(&PTR_singleton_00bc2628, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc38c0, 0, 8));
  }
  bVar1 = puVar5[0x104];
  uVar15 = (uint)bVar1;
  if (bVar1 != 0) {
    uVar15 = *(int *)(*(long *)puVar4 + 100) + 1;
  }
  *(uint *)(*(long *)puVar4 + 100) = uVar15;
  if (((*puVar2 & 1) == 0) && (iVar8 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc38c0, 0, 8)), iVar8 != 0)) {
                    /* try { // try from 003ed4b4 to 003ed4bf has its CatchHandler @ 003ed634 */
    fine_lib_Lib_MultiInput_Lib_MultiInput((Lib_MultiInput *)lift_load(&PTR_singleton_00bc2628, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__Lib_MultiInput_00bc4b18, 0, 8),lift_load(&PTR_singleton_00bc2628, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc38c0, 0, 8));
  }
  uVar7 = fine_lib_Lib_MultiInput_getMultiInputTouchNum((Lib_MultiInput *)lift_load(&PTR_singleton_00bc2628, 0, 8));
  *(undefined4 *)(*(long *)puVar4 + 0x14) = uVar7;
  if (((*puVar2 & 1) == 0) && (iVar8 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc38c0, 0, 8)), iVar8 != 0)) {
                    /* try { // try from 003ed4fc to 003ed507 has its CatchHandler @ 003ed630 */
    fine_lib_Lib_MultiInput_Lib_MultiInput((Lib_MultiInput *)lift_load(&PTR_singleton_00bc2628, 0, 8));
    lift_cxa_atexit(lift_load(&PTR__Lib_MultiInput_00bc4b18, 0, 8),lift_load(&PTR_singleton_00bc2628, 0, 8),&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc38c0, 0, 8));
  }
  lVar10 = fine_lib_Lib_MultiInput_getMultiInputDatas((Lib_MultiInput *)lift_load(&PTR_singleton_00bc2628, 0, 8));
  lVar16 = 0;
  bVar6 = false;
  pcVar17 = (char *)(lVar10 + 8);
  bVar1 = 0;
  do {
    bVar14 = bVar1;
    lVar10 = *(long *)puVar4 + lVar16 * 4;
    iVar8 = *(int *)(lVar10 + 0x50);
    bVar11 = *pcVar17 == '\0';
    if (bVar11) {
      iVar19 = 0;
    }
    else {
      iVar19 = iVar8 + 1;
      bVar6 = true;
    }
    bVar18 = !bVar11;
    *(int *)(lVar10 + 0x50) = iVar19;
    fVar23 = *(float *)(pcVar17 + -4);
    if ((*(float *)(pcVar17 + -8) != 0.0) || (fVar23 != 0.0)) {
      fVar24 = *(float *)(puVar3 + 0xc);
      *(int *)(*(long *)puVar4 + lVar16 * 4 + 0x18) =
           (int)((*(float *)(pcVar17 + -8) - fVar21) / fVar20);
      *(int *)(*(long *)puVar4 + lVar16 * 4 + 0x2c) =
           (int)((((fVar24 + -1.0) - fVar23) - fVar22) / fVar20);
    }
    pcVar17 = (char *)(pcVar17 + 0xc);
    *(bool *)(*(long *)puVar4 + lVar16 + 0x40) = !bVar11 && iVar8 == 0;
    *(bool *)(*(long *)puVar4 + lVar16 + 0x45) = bVar11 && 0 < iVar8;
    lVar10 = *(long *)puVar4 + lVar16;
    lVar16 = lVar16 + 1;
    *(bool *)(lVar10 + 0x4a) = bVar18;
    bVar1 = bVar14 | bVar18;
  } while (lVar16 != 5);
  lVar16 = *(long *)puVar4;
  *(undefined1 *)(lVar16 + 0x10) = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bbfe18, 0, 8);
  self = (CJoyPad *)(*(CJoyPad **)lift_load(&PTR_s_pInstance_00bbfe18, 0, 8));
  if (((self != (CJoyPad *)0x0) && (*(int *)(((unsigned char *)self) + 0x14) != 0)) || ((bool)(bVar14 | bVar18))) {
    iVar8 = *(int *)(lVar16 + 0x6c) + 1;
  }
  else {
    iVar8 = 0;
  }
  *(int *)(lVar16 + 0x6c) = iVar8;
  if ((0x11 < iVar8) || (iVar8 == 1)) {
    if (0xc < iVar8) {
      *(int *)(lVar16 + 0x6c) = 0xc;
    }
    *(undefined1 *)(lVar16 + 0x10) = 1;
  }
  if (*(int *)(lVar16 + 0x68) == 1) {
    if (bVar6) {
      *(undefined4 *)(lVar16 + 0x68) = 0;
      if (self == (CJoyPad *)0x0) {
        self = (CJoyPad *)(lift_new(0x3c));
        *(undefined8 *)(((unsigned char *)self) + 8) = 0;
        *(undefined8 *)self = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x34) = 0;
        *(undefined8 *)(((unsigned char *)self) + 0x2c) = 0;
        *(CJoyPad **)puVar2 = self;
      }
      *(undefined4 *)self = 0;
      *(undefined4 *)(*(long *)puVar2 + 4) = 0;
      self = (CJoyPad *)(*(CJoyPad **)puVar2);
      *(undefined4 *)(((unsigned char *)self) + 0x38) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
      *(undefined8 *)(((unsigned char *)self) + 8) = 0;
    }
    if (self == (CJoyPad *)0x0) {
      self = (CJoyPad *)(lift_new(0x3c));
      *(undefined8 *)(((unsigned char *)self) + 8) = 0;
      *(undefined8 *)self = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x34) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x2c) = 0;
      *(CJoyPad **)puVar2 = self;
    }
    CJoyPad_Action(self);
  }
  else {
    if (self == (CJoyPad *)0x0) {
      self = (CJoyPad *)(lift_new(0x3c));
      *(undefined8 *)(((unsigned char *)self) + 8) = 0;
      *(undefined8 *)self = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x34) = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x2c) = 0;
      *(CJoyPad **)puVar2 = self;
    }
    *(undefined4 *)self = 0;
    *(undefined4 *)(*(long *)puVar2 + 4) = 0;
    lVar16 = *(long *)puVar2;
    *(undefined4 *)(lVar16 + 0x38) = 0;
    *(undefined8 *)(lVar16 + 0x30) = 0;
    *(undefined8 *)(lVar16 + 0x28) = 0;
    *(undefined8 *)(lVar16 + 0x20) = 0;
    *(undefined8 *)(lVar16 + 0x18) = 0;
    *(undefined8 *)(lVar16 + 0x10) = 0;
    *(undefined8 *)(lVar16 + 8) = 0;
    if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
       (iVar8 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar5 = (decltype(puVar5))lift_load(&PTR_vtable_00bc4a28, 0, 8),
       puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc21c0, 0, 8), iVar8 != 0)) {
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
      *(undefined **)puVar2 = puVar5 + 0x10;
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
      iVar8 = *(int *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x14);
    }
    else {
      iVar8 = *(int *)((*(unsigned char **)&PTR_singleton_00bc21c0) + 0x14);
    }
    if (iVar8 != 0) {
      *(undefined4 *)(*(long *)puVar4 + 0x68) = 1;
    }
  }
  return;
}


static lift_fn_register lift_reg_CCursor_Action(0x2ecf7cUL, (void *)static_cast<void (*)()>(&CCursor_Action));
