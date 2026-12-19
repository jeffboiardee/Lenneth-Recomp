#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// xpTPageSetXYACParam @ 0x4db8fc

/* xpLibgpu_xpTPageSetXYACParam(unsigned int) */

void xpLibgpu_xpTPageSetXYACParam(uint param_1)

{
  uint uVar1;
  undefined *puVar2;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_g_xpDEnv_00bc38b8, 0, 8);
  *(ushort *)((*(unsigned char **)&PTR_g_xpDEnv_00bc38b8) + 0x24) = (ushort)(param_1 >> 5) & 3;
  uVar1 = param_1 >> 2 & 0x200 | (param_1 >> 4 & 1) << 8;
  *(uint *)puVar2 = param_1 >> 7 & 3;
  *(short *)(puVar2 + 6) = (short)((param_1 & 0xf) << 6);
  *(ushort *)(puVar2 + 4) = (ushort)param_1;
  *(short *)(puVar2 + 8) = (short)uVar1;
  *(ushort *)(puVar2 + 10) = (ushort)(uVar1 >> 4) | (ushort)param_1 & 0xf;
  puVar2[0x31] = (param_1 & 0x3000) != 0;
  return;
}


static lift_fn_register lift_reg_xpLibgpu_xpTPageSetXYACParam(0x3db8fcUL, (void *)static_cast<void (*)(uint)>(&xpLibgpu_xpTPageSetXYACParam));
