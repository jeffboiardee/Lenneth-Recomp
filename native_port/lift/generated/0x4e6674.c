#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// xplibgpu_ImageConvBpp4toBpp32 @ 0x4e6674

/* xplibgpu_ImageConvBpp4toBpp32(unsigned int*, void const*, unsigned int, unsigned int, unsigned
   int, unsigned int const*) */

void xplibgpu_ImageConvBpp4toBpp32
               (uint *param_1,void *param_2,uint param_3,uint param_4,uint param_5,uint *param_6)

{
  ulong uVar1;
  long lVar2;
  ulong uVar3;
  
  if (param_4 != 0) {
    uVar1 = 0;
    do {
      if (param_3 >> 4 != 0) {
        lVar2 = 0;
        do {
          uVar3 = *(ulong *)((long)param_2 + lVar2);
          lVar2 = lVar2 + 8;
          *param_1 = param_6[uVar3 & 0xf];
          param_1[1] = param_6[uVar3 >> 4 & 0xf];
          param_1[2] = param_6[uVar3 >> 8 & 0xf];
          param_1[3] = param_6[uVar3 >> 0xc & 0xf];
          param_1[4] = param_6[uVar3 >> 0x10 & 0xf];
          param_1[5] = param_6[uVar3 >> 0x14 & 0xf];
          param_1[6] = param_6[uVar3 >> 0x18 & 0xf];
          param_1[7] = param_6[uVar3 >> 0x1c & 0xf];
          param_1[8] = param_6[uVar3 >> 0x20 & 0xf];
          param_1[9] = param_6[uVar3 >> 0x24 & 0xf];
          param_1[10] = param_6[uVar3 >> 0x28 & 0xf];
          param_1[0xb] = param_6[uVar3 >> 0x2c & 0xf];
          param_1[0xc] = param_6[uVar3 >> 0x30 & 0xf];
          param_1[0xd] = param_6[uVar3 >> 0x34 & 0xf];
          param_1[0xe] = param_6[uVar3 >> 0x38 & 0xf];
          param_1[0xf] = *(uint *)((long)param_6 + (uVar3 >> 0x3a & 0x3c));
          param_1 = param_1 + 0x10;
        } while ((ulong)(param_3 >> 4) * 8 != lVar2);
      }
      uVar1 = uVar1 + 1;
      param_2 = (void *)((long)param_2 + (ulong)(param_5 >> 4) * 8);
    } while (uVar1 != param_4);
  }
  return;
}


static lift_fn_register lift_reg_xplibgpu_ImageConvBpp4toBpp32(0x3e6674UL, (void *)static_cast<void (*)(uint *, void *, uint, uint, uint, uint *)>(&xplibgpu_ImageConvBpp4toBpp32));
