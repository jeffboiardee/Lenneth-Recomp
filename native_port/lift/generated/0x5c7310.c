#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// PlaySE @ 0x5c7310

/* CSoundDriver_PlaySE(int, unsigned char*, unsigned short, int, int*, int, int, int) */

void CSoundDriver_PlaySE(int param_1,uchar *param_2,ushort param_3,int param_4,int *param_5,int param_6,
               int param_7,int param_8)

{
  CSoundDriver_PlaySE_vag((CSoundDriver *)param_1,param_2,param_3,param_4,0,param_6,0,param_7,param_8);
  return;
}


static lift_fn_register lift_reg_CSoundDriver_PlaySE(0x4c7310UL, (void *)static_cast<void (*)(int, uchar *, ushort, int, int *, int, int, int)>(&CSoundDriver_PlaySE));
