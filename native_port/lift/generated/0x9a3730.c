#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_d_main_controller @ 0x9a3730

void lift_c_jinit_d_main_controller(long *param_1,int param_2) LIFT_C_LABEL("jinit_d_main_controller");
void lift_c_jinit_d_main_controller(long *param_1,int param_2)

{
  int *piVar1;
  int *piVar2;
  int *piVar3;
  int *piVar4;
  uint uVar5;
  undefined8 *puVar6;
  long lVar7;
  long lVar8;
  undefined8 uVar9;
  int iVar10;
  undefined8 *puVar11;
  int iVar12;
  long lVar13;
  int iVar14;
  int iVar15;
  long lVar16;
  
  puVar6 = (undefined8 *)lift_icall((void *)(param_1[1]), param_1,1,0x88);
  param_1[0x49] = (long)puVar6;
  *puVar6 = (undefined8)(lift_code_addr(LAB_009a3258));
  if (param_2 != 0) {
    puVar11 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar11 + 5) = 3;
    lift_fcall((unsigned long)(*puVar11), param_1);
  }
  if (*(int *)(param_1[0x50] + 0x10) == 0) {
    iVar14 = *(int *)((long)param_1 + 0x1ac);
    iVar10 = (int)param_1[7];
    lVar13 = param_1[0x26];
    iVar15 = iVar14;
  }
  else {
    iVar14 = *(int *)((long)param_1 + 0x1ac);
    if (iVar14 < 2) {
      puVar11 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar11 + 5) = 0x30;
      lift_fcall((unsigned long)(*puVar11), param_1);
      iVar14 = *(int *)((long)param_1 + 0x1ac);
    }
    lVar16 = param_1[0x49];
    lVar7 = lift_icall((void *)(param_1[1]), param_1,1,
                       -(ulong)((*(uint *)(param_1 + 7) & 0x7fffffff) >> 0x1e) & 0xfffffff800000000
                       | (ulong)(*(uint *)(param_1 + 7) << 1) << 3);
    lVar13 = param_1[0x26];
    iVar10 = (int)param_1[7];
    *(long *)(lVar16 + 0x68) = lVar7;
    *(long *)(lVar16 + 0x70) = lVar7 + (long)iVar10 * 8;
    if (0 < iVar10) {
      lVar7 = 0;
      iVar15 = 0;
      do {
        piVar1 = (int *)(lVar13 + 0xc);
        piVar2 = (int *)(lVar13 + 0x28);
        iVar15 = iVar15 + 1;
        lVar13 = lVar13 + 0x60;
        iVar10 = 0;
        if (*(int *)((long)param_1 + 0x1ac) != 0) {
          iVar10 = (*piVar1 * *piVar2) / *(int *)((long)param_1 + 0x1ac);
        }
        uVar5 = iVar10 * (iVar14 + 4);
        lVar8 = lift_icall((void *)(param_1[1]), param_1,1,
                           -(ulong)((uVar5 & 0x7fffffff) >> 0x1e) & 0xfffffff800000000 |
                           (ulong)(uVar5 * 2) << 3);
        lVar8 = lVar8 + (long)iVar10 * 8;
        iVar10 = (int)param_1[7];
        *(long *)(*(long *)(lVar16 + 0x68) + lVar7) = lVar8;
        *(long *)(*(long *)(lVar16 + 0x70) + lVar7) = lVar8 + (long)(int)uVar5 * 8;
        lVar7 = lVar7 + 8;
      } while (iVar15 < iVar10);
      lVar13 = param_1[0x26];
    }
    iVar14 = *(int *)((long)param_1 + 0x1ac);
    iVar15 = iVar14 + 2;
  }
  iVar12 = 0;
  puVar6 = (undefined8 *)(puVar6 + 2);
  if (0 < iVar10) {
    while( true ) {
      piVar1 = (int *)(lVar13 + 0x28);
      piVar2 = (int *)(lVar13 + 0xc);
      piVar3 = (int *)(lVar13 + 0x24);
      iVar12 = iVar12 + 1;
      piVar4 = (int *)(lVar13 + 0x1c);
      lVar13 = lVar13 + 0x60;
      iVar10 = 0;
      if (iVar14 != 0) {
        iVar10 = (*piVar2 * *piVar1) / iVar14;
      }
      uVar9 = lift_icall((void *)(param_1[1] + 0x10), param_1,1,*piVar3 * *piVar4,iVar10 * iVar15);
      lVar7 = param_1[7];
      *puVar6 = (undefined8)(uVar9);
      if ((int)lVar7 <= iVar12) break;
      iVar14 = *(int *)((long)param_1 + 0x1ac);
      puVar6 = (undefined8 *)(puVar6 + 1);
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_d_main_controller_8a3730(0x8a3730UL, (void *)static_cast<void (*)(long *, int)>(&lift_c_jinit_d_main_controller));
