#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// buttonData @ 0x4ae0fc

/* WindowManager_ButtonDataMgr_buttonData(unsigned int) */

long __thiscall WindowManager_ButtonDataMgr_buttonData(ButtonDataMgr *self,uint param_1)

{
  return *(long *)(((unsigned char *)self) + 8) + (ulong)param_1 * 0x48;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_buttonData(0x3ae0fcUL, (void *)static_cast<long (*)(ButtonDataMgr *, uint)>(&WindowManager_ButtonDataMgr_buttonData));
