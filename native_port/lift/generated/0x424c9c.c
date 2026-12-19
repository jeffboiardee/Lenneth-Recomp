#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00423938(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_00423938");
void _saveBinary(unsigned char *, int, char *, int);
// OverWriteSaveData @ 0x424c9c

/* CVPDataBase_OverWriteSaveData(int, void*, void*) */

void __thiscall
CVPDataBase_OverWriteSaveData(CVPDataBase *self,int param_1,void *param_2,void *param_3)

{
  long lVar1;
  undefined *puVar2;
  uchar *puVar3;
  uchar *__dest;
  undefined8 extraout_x1;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  char acStack_158 [256];
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  if ((uint)param_1 < 4) {
    puVar3 = (uchar *)(malloc(0xdc));
    uVar4 = *(undefined8 *)param_2;
    uVar6 = *(undefined8 *)((long)param_2 + 0x18);
    uVar5 = *(undefined8 *)((long)param_2 + 0x10);
    *(undefined8 *)(puVar3 + 8) = *(undefined8 *)((long)param_2 + 8);
    *(undefined8 *)puVar3 = uVar4;
    *(undefined8 *)(puVar3 + 0x18) = uVar6;
    *(undefined8 *)(puVar3 + 0x10) = uVar5;
    uVar4 = *(undefined8 *)((long)param_2 + 0x40);
    uVar6 = *(undefined8 *)((long)param_2 + 0x58);
    uVar5 = *(undefined8 *)((long)param_2 + 0x50);
    uVar8 = *(undefined8 *)((long)param_2 + 0x28);
    uVar7 = *(undefined8 *)((long)param_2 + 0x20);
    uVar10 = *(undefined8 *)((long)param_2 + 0x38);
    uVar9 = *(undefined8 *)((long)param_2 + 0x30);
    *(undefined8 *)(puVar3 + 0x48) = *(undefined8 *)((long)param_2 + 0x48);
    *(undefined8 *)(puVar3 + 0x40) = uVar4;
    *(undefined8 *)(puVar3 + 0x58) = uVar6;
    *(undefined8 *)(puVar3 + 0x50) = uVar5;
    *(undefined8 *)(puVar3 + 0x28) = uVar8;
    *(undefined8 *)(puVar3 + 0x20) = uVar7;
    *(undefined8 *)(puVar3 + 0x38) = uVar10;
    *(undefined8 *)(puVar3 + 0x30) = uVar9;
    uVar4 = *(undefined8 *)((long)param_2 + 0x80);
    uVar6 = *(undefined8 *)((long)param_2 + 0x98);
    uVar5 = *(undefined8 *)((long)param_2 + 0x90);
    uVar8 = *(undefined8 *)((long)param_2 + 0x68);
    uVar7 = *(undefined8 *)((long)param_2 + 0x60);
    uVar10 = *(undefined8 *)((long)param_2 + 0x78);
    uVar9 = *(undefined8 *)((long)param_2 + 0x70);
    *(undefined8 *)(puVar3 + 0x88) = *(undefined8 *)((long)param_2 + 0x88);
    *(undefined8 *)(puVar3 + 0x80) = uVar4;
    *(undefined8 *)(puVar3 + 0x98) = uVar6;
    *(undefined8 *)(puVar3 + 0x90) = uVar5;
    *(undefined8 *)(puVar3 + 0x68) = uVar8;
    *(undefined8 *)(puVar3 + 0x60) = uVar7;
    *(undefined8 *)(puVar3 + 0x78) = uVar10;
    *(undefined8 *)(puVar3 + 0x70) = uVar9;
    uVar4 = *(undefined8 *)((long)param_2 + 0xcc);
    uVar10 = *(undefined8 *)((long)param_2 + 0xb8);
    uVar9 = *(undefined8 *)((long)param_2 + 0xb0);
    uVar6 = *(undefined8 *)((long)param_2 + 200);
    uVar5 = *(undefined8 *)((long)param_2 + 0xc0);
    uVar8 = *(undefined8 *)((long)param_2 + 0xa8);
    uVar7 = *(undefined8 *)((long)param_2 + 0xa0);
    *(undefined8 *)(puVar3 + 0xd4) = *(undefined8 *)((long)param_2 + 0xd4);
    *(undefined8 *)(puVar3 + 0xcc) = uVar4;
    *(undefined8 *)(puVar3 + 0xb8) = uVar10;
    *(undefined8 *)(puVar3 + 0xb0) = uVar9;
    *(undefined8 *)(puVar3 + 200) = uVar6;
    *(undefined8 *)(puVar3 + 0xc0) = uVar5;
    *(undefined8 *)(puVar3 + 0xa8) = uVar8;
    *(undefined8 *)(puVar3 + 0xa0) = uVar7;
    __dest = (uchar *)(malloc(0x2364));
    memcpy(__dest,param_3,0x2364);
    puVar2 = (decltype(puVar2))lift_load(&PTR_s_instance_00bc0fd0, 0, 8);
    FUN_00423938(acStack_158);
    _saveBinary(puVar3,0xdc,acStack_158,0);
    FUN_00423938(acStack_158,extraout_x1,"VP_%s_%02d",*(undefined8 *)(puVar2 + 0x58),param_1);
    _saveBinary(__dest,0x2364,acStack_158,0);
  }
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CVPDataBase_OverWriteSaveData(0x324c9cUL, (void *)static_cast<void (*)(CVPDataBase *, int, void *, void *)>(&CVPDataBase_OverWriteSaveData));
