#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// storeImage2 @ 0x4f681c

/* XpPs1VRam_storeImage2(PS1_RECT const*, unsigned int*) */

undefined8 XpPs1VRam_storeImage2(PS1_RECT *param_1,uint *param_2)

{
  ushort uVar1;
  int iVar2;
  undefined *puVar3;
  ulong uVar4;
  int iVar5;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_gTPage_00bbfda0, 0, 8);
  if (0 < *(short *)(((unsigned char *)param_1) + 6)) {
    iVar5 = (int)*(short *)(((unsigned char *)param_1) + 2);
    uVar1 = *(ushort *)(((unsigned char *)param_1) + 4);
    uVar4 = (ulong)uVar1;
    iVar2 = (int)*(short *)(((unsigned char *)param_1) + 2) << 10;
    do {
      if (uVar1 != 0) {
        memmove(param_2,puVar3 + (long)(iVar2 + *(short *)param_1) * 2,
                -(uVar4 >> 0xf) & 0xfffffffffffe0000 | uVar4 << 1);
      }
      uVar1 = *(ushort *)(((unsigned char *)param_1) + 4);
      uVar4 = (ulong)uVar1;
      iVar5 = iVar5 + 1;
      iVar2 = iVar2 + 0x400;
      param_2 = (uint *)((long)param_2 + uVar4 * 2);
    } while (iVar5 < (int)*(short *)(((unsigned char *)param_1) + 6) + (int)*(short *)(((unsigned char *)param_1) + 2));
  }
  return 0;
}


static lift_fn_register lift_reg_XpPs1VRam_storeImage2(0x3f681cUL, (void *)static_cast<undefined8 (*)(PS1_RECT *, uint *)>(&XpPs1VRam_storeImage2));
