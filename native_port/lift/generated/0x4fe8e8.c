#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// PlaySE @ 0x4fe8e8

/* PlaySE(unsigned char*, unsigned short, int, int*, int) */

void PlaySE(uchar *param_1,ushort param_2,int param_3,int *param_4,int param_5)

{
  CSoundDriver_PlaySE((int)*(undefined8 *)lift_load(&PTR_pSound_00bc5c48, 0, 8),(uchar *)0x0,(ushort)param_1,
             param_2 & 0xff |
             ((uint)(param_2 >> 8) * (uint)*(byte *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x5ee) >> 7) <<
             8,(int *)(ulong)(uint)param_3,(int)param_4,param_5,-1);
  return;
}


static lift_fn_register lift_reg_PlaySE(0x3fe8e8UL, (void *)static_cast<void (*)(uchar *, ushort, int, int *, int)>(&PlaySE));
