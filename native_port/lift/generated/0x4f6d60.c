#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// storeClut32 @ 0x4f6d60

/* XpPs1VRam_storeClut32(int, int, int, bool, bool, unsigned int*) */

bool XpPs1VRam_storeClut32(int param_1,int param_2,int param_3,bool param_4,bool param_5,uint *param_6)

{
  uint *puVar1;
  ulong uVar2;
  bool bVar3;
  ushort *puVar4;
  uint uVar5;
  long lVar6;
  ulong uVar7;
  
  lVar6 = (long)(param_2 + param_3 * 0x400);
  if (param_5) {
    if (0 < param_1) {
      uVar2 = (ulong)(uint)param_1;
      puVar4 = (ushort *)((*(unsigned char **)&PTR_gTPage_00bbfda0) + lVar6 * 2);
      do {
        if ((short)*puVar4 < 1) {
          uVar5 = 0;
        }
        else {
          uVar5 = (&DAT_00d26550)[*puVar4];
        }
        *param_6 = uVar5;
        uVar2 = uVar2 - 1;
        puVar4 = (ushort *)(puVar4 + 1);
        param_6 = param_6 + 1;
      } while (uVar2 != 0);
    }
    return false;
  }
  bVar3 = false;
  if (param_1 < 1) {
    return false;
  }
  uVar2 = (ulong)(uint)param_1;
  puVar4 = (ushort *)((*(unsigned char **)&PTR_gTPage_00bbfda0) + lVar6 * 2);
  uVar7 = (ulong)*puVar4;
  if (-1 < (short)*puVar4) goto LAB_004f6e0c;
  do {
    uVar7 = (ulong)((&DAT_00d26550)[uVar7 & 0x7fff] | 0xff000000);
    puVar1 = (uint *)(param_6);
    while( true ) {
      param_6 = puVar1 + 1;
      *puVar1 = (uint)uVar7;
      uVar2 = uVar2 - 1;
      puVar4 = (ushort *)(puVar4 + 1);
      if (uVar2 == 0) {
        return bVar3;
      }
      uVar7 = (ulong)*puVar4;
      if ((short)*puVar4 < 0) break;
LAB_004f6e0c:
      puVar1 = (uint *)(param_6);
      if ((int)uVar7 != 0) {
        uVar7 = (ulong)(uint)(&DAT_00d26550)[uVar7];
        bVar3 = param_4;
      }
    }
  } while( true );
}


static lift_fn_register lift_reg_XpPs1VRam_storeClut32(0x3f6d60UL, (void *)static_cast<bool (*)(int, int, int, bool, bool, uint *)>(&XpPs1VRam_storeClut32));
