#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// storeImageBpp16ToBpp32 @ 0x4f6bf8

/* XpPs1VRam_storeImageBpp16ToBpp32(PS1_RECT const*, unsigned int*) */

void XpPs1VRam_storeImageBpp16ToBpp32(PS1_RECT *param_1,uint *param_2)

{
  undefined *puVar1;
  uint uVar2;
  short sVar3;
  short sVar4;
  uint uVar5;
  ulong uVar6;
  ulong uVar7;
  
  sVar3 = *(short *)(((unsigned char *)param_1) + 6);
  if ((int)sVar3 != 0) {
    sVar4 = *(short *)(((unsigned char *)param_1) + 4);
    uVar6 = (long)sVar4 & 0xffffffff;
    uVar5 = 0;
    puVar1 = (*(unsigned char **)&PTR_gTPage_00bbfda0) + (long)((int)*(short *)((unsigned char *)param_1) + *(short *)(((unsigned char *)param_1) + 2) * 0x400) * 2;
    do {
      if (sVar4 != 0) {
        uVar7 = 0;
        do {
          uVar2 = 0xff000000;
          if (*(ushort *)(puVar1 + uVar7 * 2) != 0x8000) {
            uVar2 = (&DAT_00d26550)[(ulong)*(ushort *)(puVar1 + uVar7 * 2) & 0x7fff];
          }
          param_2[uVar7] = uVar2;
          uVar7 = uVar7 + 1;
        } while (uVar7 < uVar6);
      }
      uVar5 = uVar5 + 1;
      puVar1 = (undefined *)(puVar1 + 0x800);
      param_2 = param_2 + uVar6;
    } while (uVar5 < (uint)(int)sVar3);
  }
  return;
}


static lift_fn_register lift_reg_XpPs1VRam_storeImageBpp16ToBpp32(0x3f6bf8UL, (void *)static_cast<void (*)(PS1_RECT *, uint *)>(&XpPs1VRam_storeImageBpp16ToBpp32));
