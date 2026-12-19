#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// xpSetPrimDrawArea @ 0x4eba34

/* xpSetPrimDrawArea(unsigned long*, unsigned char*&, PS1_RECT const*) */

ulong * xpSetPrimDrawArea(ulong *param_1,uchar **param_2,PS1_RECT *param_3)

{
  ulong *puVar1;
  
  puVar1 = (ulong *)*param_2;
  *puVar1 = *param_1 & 0xfffffffffffffffc | *puVar1 & 3;
  *param_1 = (ulong)*param_2 & 0xfffffffffffffffc | *param_1 & 3;
  *param_2 = *param_2 + 0x10;
  *(undefined4 *)(puVar1 + 1) = 0xf0000000;
  *puVar1 = *puVar1 | 3;
  *(uint *)(puVar1 + 1) =
       (uint)*(ushort *)param_3 | (uint)*(ushort *)(((unsigned char *)param_3) + 2) << 10 | 0xf0000000;
  *(undefined4 *)((long)puVar1 + 0xc) = *(undefined4 *)(((unsigned char *)param_3) + 4);
  return puVar1;
}


static lift_fn_register lift_reg_xpSetPrimDrawArea(0x3eba34UL, (void *)static_cast<ulong * (*)(ulong *, uchar **, PS1_RECT *)>(&xpSetPrimDrawArea));
