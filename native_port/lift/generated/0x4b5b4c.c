#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// update @ 0x4b5b4c

/* LoopScrollAttachment_update(float) */

void __thiscall LoopScrollAttachment_update(LoopScrollAttachment *self,float param_1)

{
  long lVar1;
  int iVar2;
  undefined *puVar3;
  undefined2 *puVar4;
  StInfoSSAE *this_00;
  int iVar5;
  int iVar6;
  bool bVar7;
  ulong uVar8;
  long lVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  
  iVar6 = *(int *)(((unsigned char *)self) + 0x38);
  fVar12 = 0.0;
  if (0 < iVar6) {
    fVar12 = *(float *)(((unsigned char *)self) + 0x8c);
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x6c) = 0x0;
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_pInstance_00bc1f68, 0, 8);
  if (((unsigned char *)self)[0x74] != (unsigned char)0x0) {
    if (*(long *)lift_load(&PTR_s_pInstance_00bc1f68, 0, 8) == 0) {
      puVar4 = (undefined2 *)(lift_new(0x74));
      *puVar4 = 0;
      *(undefined1 *)(puVar4 + 1) = 0;
      *(undefined1 *)(puVar4 + 0x38) = 0;
      *(undefined8 *)(puVar4 + 2) = 0;
      *(undefined8 *)((long)puVar4 + 9) = 0;
      *(undefined8 *)(puVar4 + 0xe) = 0;
      *(undefined8 *)(puVar4 + 10) = 0;
      *(undefined8 *)(puVar4 + 0x16) = 0;
      *(undefined8 *)(puVar4 + 0x12) = 0;
      *(undefined8 *)(puVar4 + 0x1e) = 0;
      *(undefined8 *)(puVar4 + 0x1a) = 0;
      *(undefined8 *)((long)puVar4 + 0x47) = 0;
      *(undefined8 *)((long)puVar4 + 0x3f) = 0;
      *(undefined8 *)(puVar4 + 0x2c) = 0;
      *(undefined8 *)(puVar4 + 0x28) = 0;
      *(undefined8 *)(puVar4 + 0x34) = 0;
      *(undefined8 *)(puVar4 + 0x30) = 0;
      *(undefined2 **)puVar3 = puVar4;
      iVar5 = *(int *)(puVar4 + 0x34);
    }
    else {
      iVar5 = *(int *)(*(long *)(*(unsigned char **)&PTR_s_pInstance_00bc1f68) + 0x68);
    }
    if (iVar5 == 0) {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x74) = 0x0;
    }
    if (*(int *)(((unsigned char *)self) + 0x40) < 1) {
      iVar5 = 0;
    }
    else {
      iVar5 = *(int *)(((unsigned char *)self) + 0x24) * *(int *)(((unsigned char *)self) + 0x40);
    }
    iVar2 = *(int *)(((unsigned char *)self) + 0x78);
    if ((iVar2 < iVar5) || (iVar5 + *(int *)(((unsigned char *)self) + 0x80) * *(int *)(((unsigned char *)self) + 0x7c) + -1 < iVar2)) {
      fVar10 = -*(float *)(((unsigned char *)self) + 0x88);
      if (iVar5 <= iVar2) {
        fVar10 = *(float *)(((unsigned char *)self) + 0x88);
      }
      param_1 = fVar10 + 0.0;
      *(float *)(((unsigned char *)self) + 0x84) = param_1;
    }
    else {
      if (*(float *)(((unsigned char *)self) + 0x84) <= 0.0) {
        if (*(float *)(((unsigned char *)self) + 0x84) < 0.0) {
          param_1 = 0.0 - *(float *)(((unsigned char *)self) + 0x88);
          if (*(float *)(((unsigned char *)self) + 0x54) + param_1 < 0.0) {
            param_1 = -*(float *)(((unsigned char *)self) + 0x54);
            *(undefined4 *)(((unsigned char *)self) + 0x84) = 0;
          }
          goto LAB_004b5c90;
        }
        *(unsigned char *)((char *)((unsigned char *)self) + 0x74) = 0x0;
      }
      else {
        *(undefined4 *)(((unsigned char *)self) + 0x84) = 0;
      }
      param_1 = 0.0;
    }
  }
LAB_004b5c90:
  fVar10 = *(float *)(((unsigned char *)self) + 0x50);
  if ((param_1 + fVar10 < 0.0) && (param_1 = 0.0, fVar10 != 0.0)) {
    param_1 = -fVar10;
  }
  fVar11 = fVar12 + (float)iVar6;
  if ((fVar11 < fVar10 + param_1) && (param_1 = 0.0, fVar10 != fVar11)) {
    param_1 = fVar11 - fVar10;
  }
  fVar11 = param_1 + *(float *)(((unsigned char *)self) + 0x54);
  *(float *)(((unsigned char *)self) + 0x50) = fVar10 + param_1;
  *(float *)(((unsigned char *)self) + 0x54) = fVar11;
  if (*(long *)(*(ScrollModule **)((unsigned char *)self) + 0x20) != 0) {
    ScrollModule_setScrollBarPos(*(ScrollModule **)self,fVar10 + param_1);
    fVar11 = *(float *)(((unsigned char *)self) + 0x54);
  }
  if (fVar11 != *(float *)(((unsigned char *)self) + 0x58)) {
    iVar6 = *(int *)(((unsigned char *)self) + 0x40);
    do {
      if (iVar6 == 0) {
        if (0.0 <= fVar11) goto LAB_004b5d70;
        bVar7 = false;
        *(undefined4 *)(((unsigned char *)self) + 0x54) = 0;
        fVar11 = 0.0;
      }
      else if (*(int *)(((unsigned char *)self) + 0x28) + iVar6 == *(int *)(((unsigned char *)self) + 0x34)) {
        if (fVar12 + *(float *)(((unsigned char *)self) + 0x20) <= fVar11) {
          fVar11 = fVar12 + *(float *)(((unsigned char *)self) + 0x20) + -1.0;
          *(float *)(((unsigned char *)self) + 0x54) = fVar11;
        }
        bVar7 = true;
      }
      else {
LAB_004b5d70:
        bVar7 = false;
      }
      fVar10 = *(float *)(((unsigned char *)self) + 0x20);
      if (fVar10 <= fVar11) {
        if (bVar7) break;
        iVar5 = *(int *)(((unsigned char *)self) + 0x24);
        *(unsigned char *)((char *)((unsigned char *)self) + 0x6c) = 0x1;
        *(float *)(((unsigned char *)self) + 0x54) = fVar11 - fVar10;
        if (0 < iVar5) {
          iVar6 = 0;
          do {
            lVar1 = *(long *)(((unsigned char *)self) + 8);
            uVar8 = *(long *)(((unsigned char *)self) + 0x10) - lVar1 >> 3;
            if ((uVar8 <= (ulong)(long)(iVar6 + *(int *)(((unsigned char *)self) + 0x44))) ||
               (uVar8 <= (ulong)(long)(iVar6 + *(int *)(((unsigned char *)self) + 0x48)))) goto LAB_004b5f44;
            lVar9 = *(long *)(lVar1 + (long)(iVar6 + *(int *)(((unsigned char *)self) + 0x48)) * 8);
            CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(lVar1 + (long)(iVar6 + *(int *)(((unsigned char *)self) + 0x44)) * 8),
                       *(float *)(lVar9 + 0x48),*(float *)(lVar9 + 0x4c) + *(float *)(((unsigned char *)self) + 0x68));
            iVar5 = *(int *)(((unsigned char *)self) + 0x24);
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar5);
          iVar6 = *(int *)(((unsigned char *)self) + 0x40);
        }
        iVar6 = iVar6 + 1;
        iVar5 = *(int *)(((unsigned char *)self) + 0x44) + iVar5;
        iVar2 = 0;
        if (iVar5 <= *(int *)(((unsigned char *)self) + 0x4c)) {
          iVar2 = iVar5;
        }
        *(int *)(((unsigned char *)self) + 0x48) = *(int *)(((unsigned char *)self) + 0x44);
        *(int *)(((unsigned char *)self) + 0x40) = iVar6;
        *(int *)(((unsigned char *)self) + 0x44) = iVar2;
      }
      else if (fVar11 < 0.0) {
        iVar5 = *(int *)(((unsigned char *)self) + 0x24);
        *(unsigned char *)((char *)((unsigned char *)self) + 0x6c) = 0x1;
        *(float *)(((unsigned char *)self) + 0x54) = fVar11 + fVar10;
        if (0 < iVar5) {
          iVar6 = 0;
          do {
            lVar1 = *(long *)(((unsigned char *)self) + 8);
            uVar8 = *(long *)(((unsigned char *)self) + 0x10) - lVar1 >> 3;
            if ((uVar8 <= (ulong)(long)(iVar6 + *(int *)(((unsigned char *)self) + 0x48))) ||
               (uVar8 <= (ulong)(long)(iVar6 + *(int *)(((unsigned char *)self) + 0x44)))) goto LAB_004b5f44;
            lVar9 = *(long *)(lVar1 + (long)(iVar6 + *(int *)(((unsigned char *)self) + 0x44)) * 8);
            CSprSSBP_StInfoSSAE_SetPos(*(StInfoSSAE **)(lVar1 + (long)(iVar6 + *(int *)(((unsigned char *)self) + 0x48)) * 8),
                       *(float *)(lVar9 + 0x48),*(float *)(lVar9 + 0x4c) - *(float *)(((unsigned char *)self) + 0x68));
            iVar5 = *(int *)(((unsigned char *)self) + 0x24);
            iVar6 = iVar6 + 1;
          } while (iVar6 < iVar5);
          iVar6 = *(int *)(((unsigned char *)self) + 0x40);
        }
        iVar6 = iVar6 + -1;
        iVar5 = *(int *)(((unsigned char *)self) + 0x48) - iVar5;
        *(int *)(((unsigned char *)self) + 0x40) = iVar6;
        *(int *)(((unsigned char *)self) + 0x44) = *(int *)(((unsigned char *)self) + 0x48);
        *(int *)(((unsigned char *)self) + 0x48) = iVar5;
        if (iVar5 < 0) {
          *(undefined4 *)(((unsigned char *)self) + 0x48) = *(undefined4 *)(((unsigned char *)self) + 0x4c);
        }
      }
      fVar11 = *(float *)(((unsigned char *)self) + 0x54);
    } while ((fVar11 < 0.0) || (*(float *)(((unsigned char *)self) + 0x20) <= fVar11));
  }
  *(float *)(((unsigned char *)self) + 0x58) = fVar11;
  if (0 < *(int *)(((unsigned char *)self) + 0x2c)) {
    uVar8 = 0;
    do {
      if ((ulong)(*(long *)(((unsigned char *)self) + 0x10) - *(long *)(((unsigned char *)self) + 8) >> 3) <= uVar8) {
LAB_004b5f44:
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      this_00 = (StInfoSSAE *)(*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + 8) + uVar8 * 8));
      CSprSSBP_StInfoSSAE_SetPos(this_00,*(float *)(((unsigned char *)this_00) + 0x48),*(float *)(((unsigned char *)this_00) + 0x4c) - param_1);
      uVar8 = uVar8 + 1;
    } while ((long)uVar8 < (long)*(int *)(((unsigned char *)self) + 0x2c));
  }
  return;
}


static lift_fn_register lift_reg_LoopScrollAttachment_update(0x3b5b4cUL, (void *)static_cast<void (*)(LoopScrollAttachment *, float)>(&LoopScrollAttachment_update));
