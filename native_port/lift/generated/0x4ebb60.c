#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// xpSetPrimDrawExFbGrp @ 0x4ebb60

/* xpSetPrimDrawExFbGrp(unsigned long*, unsigned char*&, int) */

ulong * xpSetPrimDrawExFbGrp(ulong *param_1,uchar **param_2,int param_3)

{
  ulong *puVar1;
  
  puVar1 = (ulong *)*param_2;
  *puVar1 = *param_1 & 0xfffffffffffffffc | *puVar1 & 3;
  *param_1 = (ulong)*param_2 & 0xfffffffffffffffc | *param_1 & 3;
  *param_2 = *param_2 + 0x10;
  *(uchar *)((long)puVar1 + 0xb) = 0xf2;
  *(uint *)((long)puVar1 + 0xc) = (uint)(param_3 != 0);
  *puVar1 = *puVar1 & 0xfffffffffffffffc | 1;
  return puVar1;
}


static lift_fn_register lift_reg_xpSetPrimDrawExFbGrp(0x3ebb60UL, (void *)static_cast<ulong * (*)(ulong *, uchar **, int)>(&xpSetPrimDrawExFbGrp));
