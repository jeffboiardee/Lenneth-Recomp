#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00853ef8(long *param_1,long *param_2) LIFT_C_LABEL("FUN_00853ef8");
// priorityIn @ 0x850c28

/* cocos2d_Scheduler_priorityIn(cocos2d::_listEntry**, std::function<void (float)> const&,
   void*, int, bool) */

void __thiscall
cocos2d_Scheduler_priorityIn(Scheduler *self,_listEntry **param_1,function *param_2,void *param_3,int param_4,
          bool param_5)

{
  long *plVar1;
  long *plVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  long lVar6;
  _listEntry *p_Var7;
  function *pfVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  void *pvVar11;
  void *__ptr;
  code *pcVar12;
  _listEntry *p_Var13;
  long lVar14;
  long *plVar15;
  ulong uVar16;
  int iVar17;
  long lVar18;
  undefined8 uVar19;
  ulong uVar20;
  uint *puVar21;
  _listEntry *p_Var22;
  long alStack_a0 [5];
  // local_80 is the std::function __f_ slot at +0x20 of the object, which FUN_00853ef8 reads as param_1[4].
  long *&local_80 = *reinterpret_cast<long **>(&alStack_a0[4]);
  long local_68;
  
  lVar6 = tpidr_el0;
  local_68 = *(long *)(lVar6 + 0x28);
  p_Var7 = (_listEntry *)(lift_new(0x50));
  if (p_Var7 == (_listEntry *)0x0) {
    p_Var22 = (_listEntry *)0x0;
  }
  else {
    *(undefined8 *)(((unsigned char *)p_Var7) + 0x38) = 0;
    *(undefined8 *)(((unsigned char *)p_Var7) + 0x30) = 0;
    *(undefined8 *)(((unsigned char *)p_Var7) + 0x48) = 0;
    *(undefined8 *)(((unsigned char *)p_Var7) + 0x40) = 0;
    *(undefined8 *)(((unsigned char *)p_Var7) + 0x18) = 0;
    *(undefined8 *)(((unsigned char *)p_Var7) + 0x10) = 0;
    *(undefined8 *)(((unsigned char *)p_Var7) + 0x28) = 0;
    *(undefined8 *)(((unsigned char *)p_Var7) + 0x20) = 0;
    *(undefined8 *)(((unsigned char *)p_Var7) + 8) = 0;
    *(undefined8 *)p_Var7 = 0;
    p_Var22 = (_listEntry *)(p_Var7);
  }
  pfVar8 = (function *)(*(function **)(((unsigned char *)param_2) + 0x20));
  if (pfVar8 == (function *)0x0) {
    local_80 = (long *)0x0;
  }
  else if (param_2 == pfVar8) {
    local_80 = (long *)(alStack_a0);
    lift_icall((void *)(*(long *)((unsigned char *)pfVar8) + 0x18), pfVar8,alStack_a0);
  }
  else {
    local_80 = (long *)lift_icall((void *)(*(long *)((unsigned char *)pfVar8) + 0x10), pfVar8);
  }
  FUN_00853ef8((long *)(alStack_a0), (long *)(((unsigned char *)p_Var22) + 0x10));
  if (alStack_a0 == local_80) {
    pcVar12 = (code *)(*(void **)(*local_80 + 0x20));
LAB_00850d1c:
    lift_fcall((unsigned long)((unsigned long)pcVar12));
  }
  else if (local_80 != (long *)0x0) {
    pcVar12 = (code *)(*(void **)(*local_80 + 0x28));
    goto LAB_00850d1c;
  }
  *(void **)(((unsigned char *)p_Var22) + 0x40) = param_3;
  *(int *)(((unsigned char *)p_Var22) + 0x48) = param_4;
  ((unsigned char *)p_Var22)[0x4c] = (unsigned char)param_5;
  ((unsigned char *)p_Var22)[0x4d] = (unsigned char)0x0;
  *(undefined8 *)p_Var7 = 0;
  *(undefined8 *)(((unsigned char *)p_Var7) + 8) = 0;
  p_Var13 = (_listEntry *)(*param_1);
  if (p_Var13 == (_listEntry *)0x0) {
    *param_1 = p_Var22;
    *(_listEntry **)p_Var22 = p_Var7;
  }
  else {
    p_Var7 = (_listEntry *)(p_Var13);
    do {
      if (param_4 < *(int *)(((unsigned char *)p_Var7) + 0x48)) {
        if (p_Var7 == p_Var13) {
          *(_listEntry **)(((unsigned char *)p_Var22) + 8) = p_Var13;
          *(undefined8 *)p_Var22 = *(undefined8 *)p_Var13;
          *(_listEntry **)p_Var13 = p_Var22;
          *param_1 = p_Var22;
        }
        else {
          *(_listEntry **)(((unsigned char *)p_Var22) + 8) = p_Var7;
          *(undefined8 *)p_Var22 = *(undefined8 *)p_Var7;
          *(_listEntry **)(*(long *)((unsigned char *)p_Var7) + 8) = p_Var22;
          *(_listEntry **)p_Var7 = p_Var22;
        }
        goto LAB_00850db8;
      }
      p_Var7 = (_listEntry *)(*(_listEntry **)(((unsigned char *)p_Var7) + 8));
    } while (p_Var7 != (_listEntry *)0x0);
    *(undefined8 *)p_Var22 = *(undefined8 *)p_Var13;
    *(_listEntry **)(*(long *)((unsigned char *)p_Var13) + 8) = p_Var22;
    *(_listEntry **)*param_1 = p_Var22;
  }
  *(undefined8 *)(((unsigned char *)p_Var22) + 8) = 0;
LAB_00850db8:
  puVar9 = (undefined8 *)(calloc(0x90,1));
  puVar9[2] = (undefined8)(param_3);
  *puVar9 = (undefined8)(param_1);
  puVar9[1] = (undefined8)(p_Var22);
  puVar9[0xf] = (undefined8)(puVar9 + 2);
  *(undefined4 *)(puVar9 + 0x10) = 8;
  plVar2 = (long *)(puVar9 + 10);
  if (*(long *)(((unsigned char *)self) + 0x28) == 0) {
    *(undefined8 **)(((unsigned char *)self) + 0x28) = puVar9;
    puVar10 = (undefined8 *)(malloc(0x40));
    puVar9[10] = (undefined8)(puVar10);
    if (puVar10 == (undefined8 *)0x0) goto LAB_00851220;
    puVar10[5] = (undefined8)(0);
    puVar10[4] = (undefined8)(0);
    puVar10[7] = (undefined8)(0);
    puVar10[6] = (undefined8)(0);
    puVar10[1] = (undefined8)(0);
    *puVar10 = (undefined8)(0);
    puVar10[3] = (undefined8)(0);
    puVar10[2] = (undefined8)(0);
    *(undefined8 **)(puVar9[10] + 0x18) = puVar9 + 10;
    *(undefined4 *)(*(long *)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) + 8) = 0x20;
    *(undefined4 *)(*(long *)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) + 0xc) = 5;
    *(undefined8 *)(*(long *)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) + 0x20) = 0x50;
    pvVar11 = malloc(0x200);
    **(undefined8 **)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) = (undefined8)pvVar11;
    puVar10 = (undefined8 *)**(undefined8 **)(*(long *)(((unsigned char *)self) + 0x28) + 0x50);
    if (puVar10 == (undefined8 *)0x0) goto LAB_00851220;
    puVar10[0x3d] = (undefined8)(0);
    puVar10[0x3c] = (undefined8)(0);
    puVar10[0x3f] = (undefined8)(0);
    puVar10[0x3e] = (undefined8)(0);
    puVar10[0x39] = (undefined8)(0);
    puVar10[0x38] = (undefined8)(0);
    puVar10[0x3b] = (undefined8)(0);
    puVar10[0x3a] = (undefined8)(0);
    puVar10[0x35] = (undefined8)(0);
    puVar10[0x34] = (undefined8)(0);
    puVar10[0x37] = (undefined8)(0);
    puVar10[0x36] = (undefined8)(0);
    puVar10[0x31] = (undefined8)(0);
    puVar10[0x30] = (undefined8)(0);
    puVar10[0x33] = (undefined8)(0);
    puVar10[0x32] = (undefined8)(0);
    puVar10[0x2d] = (undefined8)(0);
    puVar10[0x2c] = (undefined8)(0);
    puVar10[0x2f] = (undefined8)(0);
    puVar10[0x2e] = (undefined8)(0);
    puVar10[0x29] = (undefined8)(0);
    puVar10[0x28] = (undefined8)(0);
    puVar10[0x2b] = (undefined8)(0);
    puVar10[0x2a] = (undefined8)(0);
    puVar10[0x25] = (undefined8)(0);
    puVar10[0x24] = (undefined8)(0);
    puVar10[0x27] = (undefined8)(0);
    puVar10[0x26] = (undefined8)(0);
    puVar10[0x21] = (undefined8)(0);
    puVar10[0x20] = (undefined8)(0);
    puVar10[0x23] = (undefined8)(0);
    puVar10[0x22] = (undefined8)(0);
    puVar10[0x1d] = (undefined8)(0);
    puVar10[0x1c] = (undefined8)(0);
    puVar10[0x1f] = (undefined8)(0);
    puVar10[0x1e] = (undefined8)(0);
    puVar10[0x19] = (undefined8)(0);
    puVar10[0x18] = (undefined8)(0);
    puVar10[0x1b] = (undefined8)(0);
    puVar10[0x1a] = (undefined8)(0);
    puVar10[0x15] = (undefined8)(0);
    puVar10[0x14] = (undefined8)(0);
    puVar10[0x17] = (undefined8)(0);
    puVar10[0x16] = (undefined8)(0);
    puVar10[0x11] = (undefined8)(0);
    puVar10[0x10] = (undefined8)(0);
    puVar10[0x13] = (undefined8)(0);
    puVar10[0x12] = (undefined8)(0);
    puVar10[0xd] = (undefined8)(0);
    puVar10[0xc] = (undefined8)(0);
    puVar10[0xf] = (undefined8)(0);
    puVar10[0xe] = (undefined8)(0);
    puVar10[9] = (undefined8)(0);
    puVar10[8] = (undefined8)(0);
    puVar10[0xb] = (undefined8)(0);
    puVar10[10] = (undefined8)(0);
    puVar10[5] = (undefined8)(0);
    puVar10[4] = (undefined8)(0);
    puVar10[7] = (undefined8)(0);
    puVar10[6] = (undefined8)(0);
    puVar10[1] = (undefined8)(0);
    *puVar10 = (undefined8)(0);
    puVar10[3] = (undefined8)(0);
    puVar10[2] = (undefined8)(0);
    *(undefined4 *)(*(long *)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) + 0x38) = 0xa0111fe1;
  }
  else {
    *(undefined8 **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) + 0x18) + 0x10) = puVar9;
    lVar14 = *(long *)(((unsigned char *)self) + 0x28);
    lVar18 = *(long *)(lVar14 + 0x50);
    puVar9[0xb] = (undefined8)(*(long *)(lVar18 + 0x18) - *(long *)(lVar18 + 0x20));
    *(long **)(*(long *)(lVar14 + 0x50) + 0x18) = plVar2;
  }
  *(int *)(*(long *)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) + 0x10) =
       *(int *)(*(long *)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) + 0x10) + 1;
  lVar14 = *(long *)(((unsigned char *)self) + 0x28);
  iVar17 = *(int *)((long)puVar9 + 0x14) + -0x61c88647;
  puVar9[10] = (undefined8)(*(undefined8 *)(lVar14 + 0x50));
  uVar3 = ((uint)*(byte *)((long)puVar9 + 0x13) * 0x1000000 - iVar17) +
          (uint)*(byte *)((long)puVar9 + 0x12) * 0x10000 +
          (uint)*(byte *)((long)puVar9 + 0x11) * 0x100 + (uint)*(byte *)(puVar9 + 2) + 0x9f49bac2 ^
          0x7f76d;
  uVar4 = (iVar17 - uVar3) + 0x1124109 ^ uVar3 << 8;
  uVar5 = 0xfeedbef7 - (uVar3 + uVar4) ^ uVar4 >> 0xd;
  uVar3 = (uVar3 - uVar4) - uVar5 ^ uVar5 >> 0xc;
  uVar4 = (uVar4 - uVar5) - uVar3 ^ uVar3 << 0x10;
  uVar5 = (uVar5 - uVar3) - uVar4 ^ uVar4 >> 5;
  uVar3 = (uVar3 - uVar4) - uVar5 ^ uVar5 >> 3;
  uVar4 = (uVar4 - uVar5) - uVar3 ^ uVar3 << 10;
  uVar3 = (uVar5 - uVar3) - uVar4 ^ uVar4 >> 0xf;
  *(uint *)((long)puVar9 + 0x84) = uVar3;
  plVar15 = (long *)(*(long **)(lVar14 + 0x50));
  lVar18 = (ulong)(uVar3 & (int)(intptr_t)plVar15[1] - 1U) * 0x10;
  lVar14 = *plVar15 + lVar18;
  *(int *)(lVar14 + 8) = *(int *)(lVar14 + 8) + 1;
  lVar14 = *(long *)(((unsigned char *)self) + 0x28);
  uVar19 = *(undefined8 *)(**(long **)(lVar14 + 0x50) + lVar18);
  puVar9[0xd] = (undefined8)(0);
  puVar9[0xe] = (undefined8)(uVar19);
  lVar14 = **(long **)(lVar14 + 0x50);
  if (*(long *)(lVar14 + lVar18) != 0) {
    *(long **)(*(long *)(lVar14 + lVar18) + 0x18) = plVar2;
    lVar14 = **(long **)(*(long *)(((unsigned char *)self) + 0x28) + 0x50);
  }
  *(long **)(lVar14 + lVar18) = plVar2;
  lVar18 = **(long **)(*(long *)(((unsigned char *)self) + 0x28) + 0x50) + lVar18;
  if ((*(int *)(lVar18 + 0xc) * 10 + 10U <= *(uint *)(lVar18 + 8)) &&
     (lVar14 = *plVar2, *(int *)(lVar14 + 0x34) != 1)) {
    pvVar11 = malloc((ulong)(uint)(*(int *)(lVar14 + 8) << 1) << 4);
    if (pvVar11 == (void *)0x0) {
LAB_00851220:
                    /* WARNING: Subroutine does not return */
      exit(-1);
    }
    memset(pvVar11,0,(ulong)(uint)(*(int *)(lVar14 + 8) << 1) << 4);
    uVar3 = *(uint *)(lVar14 + 0x10) >> (ulong)(*(int *)(lVar14 + 0xc) + 1U & 0x1f);
    if ((*(int *)(lVar14 + 8) * 2 - 1U & *(uint *)(lVar14 + 0x10)) != 0) {
      uVar3 = uVar3 + 1;
    }
    *(uint *)(lVar14 + 0x28) = uVar3;
    *(undefined4 *)(*plVar2 + 0x2c) = 0;
    plVar15 = (long *)*plVar2;
    __ptr = (void *)*plVar15;
    if ((int)(intptr_t)plVar15[1] != 0) {
      uVar16 = 0;
      do {
        lVar14 = *(long *)((long)__ptr + uVar16 * 0x10);
        while (lVar14 != 0) {
          uVar20 = (ulong)((int)(intptr_t)plVar15[1] * 2 - 1U & *(uint *)(lVar14 + 0x34));
          plVar1 = (long *)((long)pvVar11 + uVar20 * 0x10);
          lVar18 = *(long *)(lVar14 + 0x20);
          puVar21 = (uint *)(plVar1 + 1);
          uVar3 = *puVar21;
          *puVar21 = uVar3 + 1;
          if (*(uint *)(plVar15 + 5) < uVar3 + 1) {
            *(int *)((long)plVar15 + 0x2c) = *(int *)((long)plVar15 + 0x2c) + 1;
            uVar3 = 0;
            if (*(uint *)(*plVar2 + 0x28) != 0) {
              uVar3 = *puVar21 / *(uint *)(*plVar2 + 0x28);
            }
            *(uint *)((long)pvVar11 + uVar20 * 0x10 + 0xc) = uVar3;
          }
          *(undefined8 *)(lVar14 + 0x18) = 0;
          *(long *)(lVar14 + 0x20) = *plVar1;
          if (*plVar1 != 0) {
            *(long *)(*plVar1 + 0x18) = lVar14;
          }
          plVar15 = (long *)*plVar2;
          *plVar1 = lVar14;
          lVar14 = lVar18;
        }
        __ptr = (void *)*plVar15;
        uVar16 = uVar16 + 1;
      } while (uVar16 < *(uint *)(plVar15 + 1));
    }
    free(__ptr);
    *(int *)(*plVar2 + 8) = *(int *)(*plVar2 + 8) << 1;
    *(int *)(*plVar2 + 0xc) = *(int *)(*plVar2 + 0xc) + 1;
    *(void **)*plVar2 = pvVar11;
    lVar14 = *plVar2;
    if (*(uint *)(lVar14 + 0x10) >> 1 < *(uint *)(lVar14 + 0x2c)) {
      iVar17 = *(int *)(lVar14 + 0x30) + 1;
    }
    else {
      iVar17 = 0;
    }
    *(int *)(lVar14 + 0x30) = iVar17;
    if (1 < *(uint *)(*plVar2 + 0x30)) {
      *(undefined4 *)(*plVar2 + 0x34) = 1;
    }
  }
  if (*(long *)(lVar6 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Scheduler_priorityIn(0x750c28UL, (void *)static_cast<void (*)(Scheduler *, _listEntry **, function *, void *, int, bool)>(&cocos2d_Scheduler_priorityIn));
