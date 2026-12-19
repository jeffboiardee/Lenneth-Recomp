#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FadeInit @ 0x512ecc

/* Camp_FadeInit(CS_FadeType, unsigned short) */

undefined8 * Camp_FadeInit(char param_1,uint param_2)

{
  uint uVar1;
  undefined2 uVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined8 *puVar5;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_AllFlag1_00bc2158, 0, 8);
  if (((((*(byte *)puVar3) >> 2 & 1) == 0) ||
      (puVar5 = (undefined8 *)Camp_SearchActionBuffer((_func_void_ACTIONDATA_ptr *)lift_load(&PTR_FadeMain_00bc3820, 0, 8))
      , puVar5 == (undefined8 *)0x0)) &&
     (puVar5 = (undefined8 *)Camp_GetActionBuffer(), puVar5 == (undefined8 *)0x0)) {
    return (undefined8 *)0x0;
  }
  puVar4 = (decltype(puVar4))lift_load(&PTR_FadeMain_00bc3820, 0, 8);
  *(uint *)puVar3 = *(uint *)puVar3 & 0xffff7fff | 4;
  uVar1 = param_2 >> 1 & 0x7fff;
  uVar2 = 0;
  if (uVar1 != 0) {
    uVar2 = (undefined2)(0x10000 / uVar1);
  }
  *puVar5 = (undefined8)(puVar4);
  *(char *)((long)puVar5 + 0x26) = param_1;
  *(short *)(puVar5 + 4) = (short)param_2;
  *(undefined2 *)((long)puVar5 + 0x22) = 0;
  *(undefined1 *)((long)puVar5 + 0x27) = 0;
  *(undefined2 *)((long)puVar5 + 0x24) = uVar2;
  switch(param_1) {
  case '\0':
  case '\b':
    *(undefined4 *)(puVar5 + 2) = 0xff00;
    break;
  case '\x02':
    *(undefined4 *)(puVar5 + 2) = 0xff00;
    goto LAB_00512fb0;
  case '\x03':
    *(undefined4 *)(puVar5 + 2) = 0;
LAB_00512fb0:
    if ((param_2 & 0xffff) == 0) {
      param_2 = 1;
    }
    uVar2 = 0;
    if ((param_2 & 0xffff) != 0) {
      uVar2 = (undefined2)(0x10000 / (param_2 & 0xffff));
    }
    *(undefined2 *)((long)puVar5 + 0x24) = uVar2;
    break;
  case '\x04':
  case '\x05':
  case '\x06':
  case '\a':
    break;
  default:
    if (param_1 != -0x6a) break;
    *(undefined4 *)(puVar5 + 2) = 0;
  case '\x01':
  case '\t':
    *(undefined4 *)(puVar5 + 2) = 0;
  }
  lift_fcall(0x3a9590UL, (void *)lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8), 0x20000, (void *)0, true);  // LiteDraw::reset(int, Node*, bool)
  return puVar5;
}


static lift_fn_register lift_reg_Camp_FadeInit(0x412eccUL, (void *)static_cast<undefined8 * (*)(char, uint)>(&Camp_FadeInit));
