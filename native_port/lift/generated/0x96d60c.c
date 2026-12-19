#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_IHDR @ 0x96d60c

void lift_c_png_set_IHDR(long param_1,uint *param_2,uint param_3,uint param_4,undefined1 param_5,
                 undefined1 param_6,undefined1 param_7,undefined1 param_8,undefined1 param_9) LIFT_C_LABEL("png_set_IHDR");
void lift_c_png_set_IHDR(long param_1,uint *param_2,uint param_3,uint param_4,undefined1 param_5,
                 undefined1 param_6,undefined1 param_7,undefined1 param_8,undefined1 param_9)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  
  if ((param_1 != 0) && (param_2 != (uint *)0x0)) {
    *param_2 = param_3;
    param_2[1] = param_4;
    *(undefined1 *)(param_2 + 9) = param_5;
    *(undefined1 *)((long)param_2 + 0x25) = param_6;
    *(undefined1 *)((long)param_2 + 0x26) = param_8;
    *(undefined1 *)((long)param_2 + 0x27) = param_9;
    *(undefined1 *)(param_2 + 10) = param_7;
    png_check_IHDR(param_1,param_3,param_4,param_5,param_6,param_7,param_8,param_9);
    bVar1 = *(byte *)((long)param_2 + 0x25);
    if (bVar1 == 3) {
      cVar3 = '\x01';
      *(undefined1 *)((long)param_2 + 0x29) = 1;
    }
    else {
      if ((bVar1 >> 1 & 1) == 0) {
        cVar2 = '\x02';
        *(undefined1 *)((long)param_2 + 0x29) = 1;
        cVar3 = '\x01';
      }
      else {
        cVar2 = '\x04';
        *(undefined1 *)((long)param_2 + 0x29) = 3;
        cVar3 = '\x03';
      }
      if ((bVar1 >> 2 & 1) != 0) {
        *(char *)((long)param_2 + 0x29) = cVar2;
        cVar3 = cVar2;
      }
    }
    bVar1 = cVar3 * (char)param_2[9];
    *(byte *)((long)param_2 + 0x2a) = bVar1;
    if (bVar1 < 8) {
      *(ulong *)(param_2 + 4) = (ulong)param_3 * (ulong)bVar1 + 7 >> 3;
    }
    else {
      *(ulong *)(param_2 + 4) = (ulong)param_3 * (ulong)(bVar1 >> 3);
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_IHDR_86d60c(0x86d60cUL, (void *)static_cast<void (*)(long, uint *, uint, uint, undefined1, undefined1, undefined1, undefined1, undefined1)>(&lift_c_png_set_IHDR));
