#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createFrameBufferTextureBPP24 @ 0x4e9730

/* XpTexClutMgr_createFrameBufferTextureBPP24(unsigned int, unsigned int, unsigned int) */

int XpTexClutMgr_createFrameBufferTextureBPP24(uint param_1,uint param_2,uint param_3)

{
  ulong uVar1;
  long lVar2;
  ulong uVar3;
  undefined1 uVar4;
  int iVar5;
  undefined1 *puVar6;
  undefined1 uVar7;
  undefined1 *puVar8;
  ulong uVar9;
  ulong uVar10;
  undefined1 *puVar11;
  undefined1 uVar12;
  int local_4c;
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  local_4c = 0;
  glActiveTexture(0x84c0);
  glGetError();
  glGenTextures(1,&local_4c);
  if ((local_4c == 0) || (iVar5 = glGetError(), iVar5 != 0)) {
    iVar5 = 0;
    goto LAB_004e9790;
  }
  if (param_2 * param_1 == 0) {
    puVar6 = (undefined1 *)0x0;
  }
  else {
    uVar3 = (ulong)(param_2 * param_1) * 3;
    puVar6 = (undefined1 *)(lift_new(uVar3));
    uVar1 = (uVar3 - 3) / 3 + 1;
    uVar4 = (undefined1)(param_3 >> 0x10);
    uVar7 = (undefined1)(param_3 >> 8);
    uVar12 = (undefined1)param_3;
    puVar8 = (undefined1 *)(puVar6);
    if (0x1f < uVar1) {
      uVar9 = uVar1 & 0x7fffffffffffffe0;
      puVar8 = (undefined1 *)(puVar6 + uVar9 * 3);
      uVar10 = uVar9;
      puVar11 = (undefined1 *)(puVar6);
      do {
        *puVar11 = uVar4;
        puVar11[1] = uVar7;
        puVar11[2] = uVar12;
        puVar11[3] = uVar4;
        puVar11[4] = uVar7;
        puVar11[5] = uVar12;
        puVar11[6] = uVar4;
        puVar11[7] = uVar7;
        puVar11[8] = uVar12;
        puVar11[9] = uVar4;
        puVar11[10] = uVar7;
        puVar11[0xb] = uVar12;
        puVar11[0xc] = uVar4;
        puVar11[0xd] = uVar7;
        puVar11[0xe] = uVar12;
        puVar11[0xf] = uVar4;
        puVar11[0x10] = uVar7;
        puVar11[0x11] = uVar12;
        puVar11[0x12] = uVar4;
        puVar11[0x13] = uVar7;
        puVar11[0x14] = uVar12;
        puVar11[0x15] = uVar4;
        puVar11[0x16] = uVar7;
        puVar11[0x17] = uVar12;
        puVar11[0x18] = uVar4;
        puVar11[0x19] = uVar7;
        puVar11[0x1a] = uVar12;
        puVar11[0x1b] = uVar4;
        puVar11[0x1c] = uVar7;
        puVar11[0x1d] = uVar12;
        puVar11[0x1e] = uVar4;
        puVar11[0x1f] = uVar7;
        puVar11[0x20] = uVar12;
        puVar11[0x21] = uVar4;
        puVar11[0x22] = uVar7;
        puVar11[0x23] = uVar12;
        puVar11[0x24] = uVar4;
        puVar11[0x25] = uVar7;
        puVar11[0x26] = uVar12;
        puVar11[0x27] = uVar4;
        puVar11[0x28] = uVar7;
        puVar11[0x29] = uVar12;
        puVar11[0x2a] = uVar4;
        puVar11[0x2b] = uVar7;
        puVar11[0x2c] = uVar12;
        puVar11[0x2d] = uVar4;
        puVar11[0x2e] = uVar7;
        puVar11[0x2f] = uVar12;
        uVar10 = uVar10 - 0x20;
        puVar11[0x30] = uVar4;
        puVar11[0x31] = uVar7;
        puVar11[0x32] = uVar12;
        puVar11[0x33] = uVar4;
        puVar11[0x34] = uVar7;
        puVar11[0x35] = uVar12;
        puVar11[0x36] = uVar4;
        puVar11[0x37] = uVar7;
        puVar11[0x38] = uVar12;
        puVar11[0x39] = uVar4;
        puVar11[0x3a] = uVar7;
        puVar11[0x3b] = uVar12;
        puVar11[0x3c] = uVar4;
        puVar11[0x3d] = uVar7;
        puVar11[0x3e] = uVar12;
        puVar11[0x3f] = uVar4;
        puVar11[0x40] = uVar7;
        puVar11[0x41] = uVar12;
        puVar11[0x42] = uVar4;
        puVar11[0x43] = uVar7;
        puVar11[0x44] = uVar12;
        puVar11[0x45] = uVar4;
        puVar11[0x46] = uVar7;
        puVar11[0x47] = uVar12;
        puVar11[0x48] = uVar4;
        puVar11[0x49] = uVar7;
        puVar11[0x4a] = uVar12;
        puVar11[0x4b] = uVar4;
        puVar11[0x4c] = uVar7;
        puVar11[0x4d] = uVar12;
        puVar11[0x4e] = uVar4;
        puVar11[0x4f] = uVar7;
        puVar11[0x50] = uVar12;
        puVar11[0x51] = uVar4;
        puVar11[0x52] = uVar7;
        puVar11[0x53] = uVar12;
        puVar11[0x54] = uVar4;
        puVar11[0x55] = uVar7;
        puVar11[0x56] = uVar12;
        puVar11[0x57] = uVar4;
        puVar11[0x58] = uVar7;
        puVar11[0x59] = uVar12;
        puVar11[0x5a] = uVar4;
        puVar11[0x5b] = uVar7;
        puVar11[0x5c] = uVar12;
        puVar11[0x5d] = uVar4;
        puVar11[0x5e] = uVar7;
        puVar11[0x5f] = uVar12;
        puVar11 = (undefined1 *)(puVar11 + 0x60);
      } while (uVar10 != 0);
      if (uVar1 == uVar9) goto LAB_004e9864;
    }
    do {
      *puVar8 = uVar4;
      puVar8[1] = uVar7;
      puVar8[2] = uVar12;
      puVar8 = (undefined1 *)(puVar8 + 3);
    } while (puVar6 + uVar3 != puVar8);
  }
LAB_004e9864:
                    /* try { // try from 004e9868 to 004e98ef has its CatchHandler @ 004e9908 */
  glBindTexture(0xde1,local_4c);
  glGetError();
  glTexImage2D(0xde1,0,0x1907,param_1,param_2,0,0x1907,0x1401,puVar6);
  glGetError();
  glTexParameteri(0xde1,0x2801,0x2600);
  glGetError();
  glTexParameteri(0xde1,0x2800,0x2600);
  glGetError();
  glTexParameteri(0xde1,0x2802,0x812f);
  glGetError();
  glTexParameteri(0xde1,0x2803,0x812f);
  glGetError();
  iVar5 = local_4c;
  if (puVar6 != (undefined1 *)0x0) {
    lift_delete(puVar6);
  }
LAB_004e9790:
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return iVar5;
}


static lift_fn_register lift_reg_XpTexClutMgr_createFrameBufferTextureBPP24(0x3e9730UL, (void *)static_cast<int (*)(uint, uint, uint)>(&XpTexClutMgr_createFrameBufferTextureBPP24));
