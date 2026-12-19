#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long FUN_0098fd70(long *param_1,ulong param_2,ulong param_3) LIFT_C_LABEL("FUN_0098fd70");
extern "C" void FUN_0098ff60(long *param_1,uint param_2) LIFT_C_LABEL("FUN_0098ff60");
extern "C" void FUN_009900c4(long param_1) LIFT_C_LABEL("FUN_009900c4");
extern "C" undefined8 * FUN_0099010c(long *param_1,uint param_2,ulong param_3) LIFT_C_LABEL("FUN_0099010c");
extern "C" long FUN_00990218(long *param_1,long *param_2,uint param_3,uint param_4,int param_5) LIFT_C_LABEL("FUN_00990218");
extern "C" long FUN_0099097c(long *param_1,uint param_2,ulong param_3,uint param_4) LIFT_C_LABEL("FUN_0099097c");
extern "C" long FUN_00990b4c(long *param_1,uint param_2,ulong param_3,uint param_4) LIFT_C_LABEL("FUN_00990b4c");
extern "C" void FUN_00990d04(long param_1) LIFT_C_LABEL("FUN_00990d04");
extern "C" long FUN_00990f40(long *param_1,ulong param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6) LIFT_C_LABEL("FUN_00990f40");
extern "C" long FUN_00991140(long *param_1,ulong param_2,undefined4 param_3,undefined4 param_4,
                 undefined4 param_5,undefined4 param_6) LIFT_C_LABEL("FUN_00991140");
// jinit_memory_mgr @ 0x991340

void lift_c_jinit_memory_mgr(long *param_1) LIFT_C_LABEL("jinit_memory_mgr");
void lift_c_jinit_memory_mgr(long *param_1)

{
  int iVar1;
  undefined8 *puVar2;
  char *param0;
  long lVar3;
  byte local_9;
  long local_8;
  
  param_1[1] = 0;
  local_8 = jpeg_mem_init();
  puVar2 = (undefined8 *)jpeg_get_small(param_1,0xa8);
  if (puVar2 == (undefined8 *)0x0) {
    jpeg_mem_term(param_1);
    lVar3 = *param_1;
    *(undefined4 *)(lVar3 + 0x2c) = 0;
    *(undefined4 *)(lVar3 + 0x28) = 0x38;
    lift_icall((void *)(*param_1), param_1);
  }
  *puVar2 = (undefined8)(lift_code_addr((const void *)FUN_0098fd70));
  puVar2[1] = (undefined8)(lift_code_addr((const void *)FUN_0099010c));
  puVar2[2] = (undefined8)(lift_code_addr((const void *)FUN_0099097c));
  puVar2[0xc] = (undefined8)(1000000000);
  puVar2[3] = (undefined8)(lift_code_addr((const void *)FUN_00990b4c));
  puVar2[0xb] = (undefined8)(local_8);
  puVar2[4] = (undefined8)(lift_code_addr((const void *)FUN_00990f40));
  puVar2[0xe] = (undefined8)(0);
  puVar2[5] = (undefined8)(lift_code_addr((const void *)FUN_00991140));
  puVar2[0x10] = (undefined8)(0);
  puVar2[6] = (undefined8)(lift_code_addr((const void *)FUN_00990d04));
  puVar2[0xd] = (undefined8)(0);
  puVar2[7] = (undefined8)(lift_code_addr(LAB_009905d0));
  puVar2[0xf] = (undefined8)(0);
  puVar2[8] = (undefined8)(lift_code_addr((const void *)FUN_00990218));
  puVar2[0x11] = (undefined8)(0);
  puVar2[9] = (undefined8)(lift_code_addr((const void *)FUN_0098ff60));
  puVar2[0x12] = (undefined8)(0);
  puVar2[10] = (undefined8)(lift_code_addr((const void *)FUN_009900c4));
  puVar2[0x13] = (undefined8)(0xa8);
  param_1[1] = (long)puVar2;
  param0 = (char *)(getenv("JPEGMEM"));
  if (param0 != (char *)0x0) {
    local_9 = 0x78;
    iVar1 = sscanf(param0,"%ld%c",&local_8,&local_9);
    if (0 < iVar1) {
      if ((local_9 & 0xdf) == 0x4d) {
        local_8 = local_8 * 1000;
      }
      puVar2[0xb] = (undefined8)(local_8 * 1000);
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_memory_mgr_891340(0x891340UL, (void *)static_cast<void (*)(long *)>(&lift_c_jinit_memory_mgr));
