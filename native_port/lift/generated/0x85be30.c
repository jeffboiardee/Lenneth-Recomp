#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// tgaLoadHeader @ 0x85be30

/* cocos2d_tgaLoadHeader(unsigned char*, unsigned long, cocos2d::sImageTGA*) */

undefined8 cocos2d_tgaLoadHeader(uchar *param_1,ulong param_2,sImageTGA *param_3)

{
  if (param_2 < 3) {
    return 0;
  }
  ((unsigned char *)param_3)[4] = *(unsigned char *)(param_1 + 2);
  if (param_2 < 0x11) {
    return 0;
  }
  *(undefined2 *)(((unsigned char *)param_3) + 6) = *(undefined2 *)(param_1 + 0xc);
  *(undefined2 *)(((unsigned char *)param_3) + 8) = *(undefined2 *)(param_1 + 0xe);
  ((unsigned char *)param_3)[5] = *(unsigned char *)(param_1 + 0x10);
  if (param_2 == 0x11) {
    return 0;
  }
  *(uint *)(((unsigned char *)param_3) + 0x18) = param_1[0x11] >> 5 & 1;
  return 1;
}


static lift_fn_register lift_reg_cocos2d_tgaLoadHeader(0x75be30UL, (void *)static_cast<undefined8 (*)(uchar *, ulong, sImageTGA *)>(&cocos2d_tgaLoadHeader));
