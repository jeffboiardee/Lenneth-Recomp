#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_upsampler @ 0x98c49c

void lift_c_jinit_upsampler(long *param_1) LIFT_C_LABEL("jinit_upsampler");
void lift_c_jinit_upsampler(long *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  undefined8 *puVar8;
  undefined8 uVar9;
  undefined8 *puVar10;
  undefined8 *puVar11;
  long lVar12;
  int iVar13;
  int *piVar14;
  code *pcVar15;
  
  puVar8 = (undefined8 *)lift_icall((void *)(param_1[1]), param_1,1,0x100);
  param_1[0x50] = (long)puVar8;
  lVar12 = param_1[0x32];
  *puVar8 = (undefined8)(lift_code_addr(LAB_0098bcc8));
  *(undefined4 *)(puVar8 + 2) = 0;
  puVar8[1] = (undefined8)(lift_code_addr(LAB_0098bce0));
  if ((int)lVar12 != 0) {
    puVar11 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar11 + 5) = 0x1a;
    lift_fcall((unsigned long)(*puVar11), param_1);
  }
  lVar12 = param_1[0x26];
  if (0 < (int)param_1[7]) {
    piVar14 = (int *)(puVar8 + 0x18);
    puVar11 = (undefined8 *)(puVar8 + 3);
    iVar13 = 0;
    puVar8 = (undefined8 *)(puVar8 + 0x1d);
    do {
      while( true ) {
        iVar1 = *(int *)(lVar12 + 0x34);
        iVar2 = *(int *)(lVar12 + 0x24);
        iVar3 = *(int *)(lVar12 + 8);
        iVar6 = 0;
        if (*(int *)((long)param_1 + 0x1ac) != 0) {
          iVar6 = (*(int *)(lVar12 + 0xc) * *(int *)(lVar12 + 0x28)) /
                  *(int *)((long)param_1 + 0x1ac);
        }
        iVar4 = (int)param_1[0x34];
        lVar7 = param_1[0x35];
        iVar5 = *(int *)((long)param_1 + 0x1a4);
        *piVar14 = iVar6;
        if (iVar1 == 0) break;
        iVar1 = 0;
        if ((int)lVar7 != 0) {
          iVar1 = (iVar3 * iVar2) / (int)lVar7;
        }
        if ((iVar6 != iVar5) || (iVar1 != iVar4)) {
          if (iVar4 == iVar1 * 2) {
            if (iVar6 == iVar5) {
              puVar11[10] = (undefined8)(lift_code_addr(LAB_0098be50));
            }
            else {
              if (iVar5 != iVar6 * 2) goto LAB_0098c604;
              puVar11[10] = (undefined8)(lift_code_addr(LAB_0098c1d4));
            }
          }
          else {
LAB_0098c604:
            iVar2 = 0;
            if (iVar1 != 0) {
              iVar2 = iVar4 / iVar1;
            }
            if (iVar4 == iVar2 * iVar1) {
              iVar1 = 0;
              if (iVar6 != 0) {
                iVar1 = iVar5 / iVar6;
              }
              if (iVar5 == iVar1 * iVar6) {
                puVar11[10] = (undefined8)(lift_code_addr(LAB_0098c0c8));
                *(char *)puVar8 = (char)iVar2;
                *(char *)((long)puVar8 + 10) = (char)iVar1;
                goto LAB_0098c628;
              }
            }
            puVar10 = (undefined8 *)*param_1;
            *(undefined4 *)(puVar10 + 5) = 0x27;
            lift_fcall((unsigned long)(*puVar10), param_1);
          }
LAB_0098c628:
          pcVar15 = (code *)(*(void **)(param_1[1] + 0x10));
          uVar9 = (decltype(uVar9))jround_up((int)param_1[0x11],(long)(int)param_1[0x34]);
          uVar9 = lift_fcall((unsigned long)((unsigned long)pcVar15), param_1,1,uVar9,*(undefined4 *)((long)param_1 + 0x1a4));
          *puVar11 = (undefined8)(uVar9);
          goto LAB_0098c544;
        }
        iVar13 = iVar13 + 1;
        puVar11[10] = (undefined8)(lift_code_addr(LAB_0098be40));
        lVar12 = lVar12 + 0x60;
        piVar14 = (int *)(piVar14 + 1);
        puVar11 = (undefined8 *)(puVar11 + 1);
        puVar8 = (undefined8 *)((long)puVar8 + 1);
        if ((int)param_1[7] <= iVar13) {
          return;
        }
      }
      puVar11[10] = (undefined8)(lift_code_addr(LAB_0098be48));
LAB_0098c544:
      iVar13 = iVar13 + 1;
      lVar12 = lVar12 + 0x60;
      piVar14 = (int *)(piVar14 + 1);
      puVar11 = (undefined8 *)(puVar11 + 1);
      puVar8 = (undefined8 *)((long)puVar8 + 1);
    } while (iVar13 < (int)param_1[7]);
  }
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_upsampler_88c49c(0x88c49cUL, (void *)static_cast<void (*)(long *)>(&lift_c_jinit_upsampler));
