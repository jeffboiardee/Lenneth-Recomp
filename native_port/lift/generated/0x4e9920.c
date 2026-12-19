#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createFrameBufferTextureBPP32 @ 0x4e9920

/* XpTexClutMgr_createFrameBufferTextureBPP32(unsigned int, unsigned int, unsigned int) */

int XpTexClutMgr_createFrameBufferTextureBPP32(uint param_1,uint param_2,uint param_3)

{
  uint uVar1;
  long lVar2;
  int iVar3;
  uint *puVar4;
  uint *puVar5;
  ulong uVar6;
  uint *puVar7;
  ulong uVar8;
  ulong uVar9;
  int local_4c;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  local_4c = 0;
  glActiveTexture(0x84c0);
  glGetError();
  glGenTextures(1,&local_4c);
  if ((local_4c == 0) || (iVar3 = glGetError(), iVar3 != 0)) {
    iVar3 = 0;
    goto LAB_004e9980;
  }
  uVar1 = param_2 * param_1;
  if (uVar1 == 0) {
    puVar4 = (uint *)0x0;
  }
  else {
    uVar9 = (ulong)uVar1 * 4;
    puVar4 = (uint *)(lift_new(uVar9));
    uVar9 = (uVar9 - 4 >> 2) + 1;
    puVar5 = (uint *)(puVar4);
    if (7 < uVar9) {
      uVar6 = uVar9 & 0x7ffffffffffffff8;
      puVar5 = (uint *)(puVar4 + uVar6);
      puVar7 = (uint *)(puVar4 + 4);
      uVar8 = uVar6;
      do {
        *(ulong *)(puVar7 + -2) = CONCAT44(param_3,param_3);
        *(ulong *)(puVar7 + -4) = CONCAT44(param_3,param_3);
        *(ulong *)(puVar7 + 2) = CONCAT44(param_3,param_3);
        *(ulong *)puVar7 = CONCAT44(param_3,param_3);
        uVar8 = uVar8 - 8;
        puVar7 = (uint *)(puVar7 + 8);
      } while (uVar8 != 0);
      if (uVar9 == uVar6) goto LAB_004e9a20;
    }
    do {
      puVar7 = (uint *)(puVar5 + 1);
      *puVar5 = param_3;
      puVar5 = (uint *)(puVar7);
    } while (puVar4 + uVar1 != puVar7);
  }
LAB_004e9a20:
                    /* try { // try from 004e9a24 to 004e9aab has its CatchHandler @ 004e9ac4 */
  glBindTexture(0xde1,local_4c);
  glGetError();
  glTexImage2D(0xde1,0,0x1908,param_1,param_2,0,0x1908,0x1401,puVar4);
  glGetError();
  glTexParameteri(0xde1,0x2801,0x2600);
  glGetError();
  glTexParameteri(0xde1,0x2800,0x2600);
  glGetError();
  glTexParameteri(0xde1,0x2802,0x812f);
  glGetError();
  glTexParameteri(0xde1,0x2803,0x812f);
  glGetError();
  iVar3 = local_4c;
  if (puVar4 != (uint *)0x0) {
    lift_delete(puVar4);
  }
LAB_004e9980:
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar3;
}


static lift_fn_register lift_reg_XpTexClutMgr_createFrameBufferTextureBPP32(0x3e9920UL, (void *)static_cast<int (*)(uint, uint, uint)>(&XpTexClutMgr_createFrameBufferTextureBPP32));
