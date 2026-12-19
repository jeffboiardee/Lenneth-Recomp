#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0098b84c(long *param_1,int param_2) LIFT_C_LABEL("FUN_0098b84c");
// jinit_d_post_controller @ 0x98bbe8

void lift_c_jinit_d_post_controller(long param_1,int param_2) LIFT_C_LABEL("jinit_d_post_controller");
void lift_c_jinit_d_post_controller(long param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined8 uVar5;
  code *pcVar6;
  
  puVar4 = (undefined8 *)lift_fcall((unsigned long)(**(undefined8 **)(param_1 + 8)), param_1,1,0x30);
  *(undefined8 **)(param_1 + 600) = puVar4;
  iVar1 = *(int *)(param_1 + 0x6c);
  puVar4[2] = (undefined8)(0);
  puVar4[3] = (undefined8)(0);
  *puVar4 = (undefined8)(lift_code_addr((const void *)FUN_0098b84c));
  if (iVar1 != 0) {
    uVar2 = *(undefined4 *)(param_1 + 0x1a4);
    *(undefined4 *)(puVar4 + 4) = uVar2;
    if (param_2 != 0) {
      iVar1 = *(int *)(param_1 + 0x90);
      iVar3 = *(int *)(param_1 + 0x88);
      pcVar6 = (code *)(*(void **)(*(long *)(param_1 + 8) + 0x20));
      uVar5 = (decltype(uVar5))jround_up(*(undefined4 *)(param_1 + 0x8c),uVar2);
      uVar5 = lift_fcall((unsigned long)((unsigned long)pcVar6), param_1,1,0,iVar1 * iVar3,uVar5,*(undefined4 *)(puVar4 + 4));
      puVar4[2] = (undefined8)(uVar5);
      return;
    }
    uVar5 = lift_icall((void *)(*(long *)(param_1 + 8) + 0x10), param_1,1,*(int *)(param_1 + 0x90) * *(int *)(param_1 + 0x88));
    puVar4[3] = (undefined8)(uVar5);
  }
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_d_post_controller_88bbe8(0x88bbe8UL, (void *)static_cast<void (*)(long, int)>(&lift_c_jinit_d_post_controller));
