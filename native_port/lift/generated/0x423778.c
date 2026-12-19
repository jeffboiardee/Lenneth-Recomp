#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CalcCrc32 @ 0x423778

/* CVPDataBase_CalcCrc32(void*, int) */

uint __thiscall CVPDataBase_CalcCrc32(CVPDataBase *self,void *param_1,int param_2)

{
  uint uVar1;
  
  if (param_2 < 1) {
    return 0;
  }
  uVar1 = 0xffffffff;
  do {
    param_2 = param_2 + -1;
    uVar1 = *(uint *)(&DAT_009dcda4 + (ulong)(uVar1 & 0xff ^ (uint)*(byte *)param_1) * 4) ^
            uVar1 >> 8;
    param_1 = (byte *)((long)param_1 + 1);
  } while (0 < param_2);
  return ~uVar1;
}


static lift_fn_register lift_reg_CVPDataBase_CalcCrc32(0x323778UL, (void *)static_cast<uint (*)(CVPDataBase *, void *, int)>(&CVPDataBase_CalcCrc32));
