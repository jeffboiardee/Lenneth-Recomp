#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clearImage2 @ 0x4f6968

/* XpPs1VRam_clearImage2(PS1_RECT const*, unsigned char, unsigned char, unsigned char) */

undefined8 XpPs1VRam_clearImage2(PS1_RECT *param_1,uchar param_2,uchar param_3,uchar param_4)

{
  long lVar1;
  undefined *puVar2;
  short sVar3;
  long lVar4;
  short sVar5;
  short sVar6;
  short sVar7;
  
  sVar3 = *(short *)(((unsigned char *)param_1) + 6);
  if (0 < sVar3) {
    sVar7 = *(short *)(((unsigned char *)param_1) + 2);
    lVar1 = (long)sVar7;
    sVar5 = *(short *)param_1;
    sVar6 = *(short *)(((unsigned char *)param_1) + 4);
    puVar2 = (*(unsigned char **)&PTR_gTPage_00bbfda0) + lVar1 * 0x800;
    do {
      if (0 < sVar6) {
        lVar4 = (long)sVar5;
        do {
          *(ushort *)(puVar2 + lVar4 * 2) =
               param_2 & 0x1f | (param_3 & 0x1f) << 5 | (param_4 & 0x1f) << 10;
          sVar5 = *(short *)param_1;
          sVar6 = *(short *)(((unsigned char *)param_1) + 4);
          lVar4 = lVar4 + 1;
        } while (lVar4 < (long)sVar6 + (long)sVar5);
        sVar7 = *(short *)(((unsigned char *)param_1) + 2);
        sVar3 = *(short *)(((unsigned char *)param_1) + 6);
      }
      lVar1 = lVar1 + 1;
      puVar2 = (undefined *)(puVar2 + 0x800);
    } while (lVar1 < (long)sVar3 + (long)sVar7);
  }
  xpLibgpu_TPageClutCacheClear(param_1);
  return 0;
}


static lift_fn_register lift_reg_XpPs1VRam_clearImage2(0x3f6968UL, (void *)static_cast<undefined8 (*)(PS1_RECT *, uchar, uchar, uchar)>(&XpPs1VRam_clearImage2));
