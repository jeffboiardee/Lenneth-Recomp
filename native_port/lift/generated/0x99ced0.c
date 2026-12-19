#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_d_coef_controller @ 0x99ced0

void lift_c_jinit_d_coef_controller(long param_1,int param_2) LIFT_C_LABEL("jinit_d_coef_controller");
void lift_c_jinit_d_coef_controller(long param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  void *__s;
  long lVar5;
  int iVar6;
  undefined8 *puVar7;
  code *pcVar8;
  
  puVar3 = (undefined8 *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0xe0);
  *(undefined8 **)(param_1 + 0x250) = puVar3;
  *puVar3 = (undefined8)(lift_code_addr(LAB_0099cb18));
  puVar3[0x1b] = (undefined8)(0);
  puVar3[2] = (undefined8)(lift_code_addr(LAB_0099c1d4));
  if (param_2 == 0) {
    __s = (void *)lift_icall((void *)(*(long *)(param_1 + 8) + 8), param_1,1,0x500);
    puVar3[8] = (undefined8)((long)__s + 0x80);
    puVar3[9] = (undefined8)((long)__s + 0x100);
    puVar3[10] = (undefined8)((long)__s + 0x180);
    puVar3[0xb] = (undefined8)((long)__s + 0x200);
    puVar3[0xc] = (undefined8)((long)__s + 0x280);
    puVar3[0xd] = (undefined8)((long)__s + 0x300);
    puVar3[0xe] = (undefined8)((long)__s + 0x380);
    puVar3[0xf] = (undefined8)((long)__s + 0x400);
    puVar3[0x10] = (undefined8)((long)__s + 0x480);
    puVar3[7] = (undefined8)(__s);
    if (*(int *)(param_1 + 0x238) == 0) {
      memset(__s,0,0x500);
    }
    puVar3[4] = (undefined8)(0);
    puVar3[1] = (undefined8)(lift_code_addr(LAB_0099ba34));
    puVar3[3] = (undefined8)(lift_code_addr(LAB_0099cb78));
    return;
  }
  iVar6 = 0;
  lVar5 = *(long *)(param_1 + 0x130);
  puVar7 = (undefined8 *)(puVar3 + 0x11);
  if (0 < *(int *)(param_1 + 0x38)) {
    do {
      iVar6 = iVar6 + 1;
      iVar1 = *(int *)(lVar5 + 0xc) * 3;
      if (*(int *)(param_1 + 0x13c) == 0) {
        iVar1 = *(int *)(lVar5 + 0xc);
      }
      pcVar8 = (code *)(*(void **)(*(long *)(param_1 + 8) + 0x28));
      uVar2 = (decltype(uVar2))jround_up(*(undefined4 *)(lVar5 + 0x1c),(long)*(int *)(lVar5 + 8));
      uVar4 = (decltype(uVar4))jround_up(*(undefined4 *)(lVar5 + 0x20),(long)*(int *)(lVar5 + 0xc));
      uVar4 = lift_fcall((unsigned long)((unsigned long)pcVar8), param_1,1,1,uVar2,uVar4,iVar1);
      iVar1 = *(int *)(param_1 + 0x38);
      *puVar7 = (undefined8)(uVar4);
      lVar5 = lVar5 + 0x60;
      puVar7 = (undefined8 *)(puVar7 + 1);
    } while (iVar6 < iVar1);
  }
  puVar3[4] = (undefined8)(puVar3 + 0x11);
  puVar3[1] = (undefined8)(lift_code_addr(LAB_0099ba3c));
  puVar3[3] = (undefined8)(lift_code_addr(LAB_0099bfd8));
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_d_coef_controller_89ced0(0x89ced0UL, (void *)static_cast<void (*)(long, int)>(&lift_c_jinit_d_coef_controller));
