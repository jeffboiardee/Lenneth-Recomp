#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// findButtonDataById @ 0x4ae10c

/* WindowManager_ButtonDataMgr_findButtonDataById(int) */

long __thiscall WindowManager_ButtonDataMgr_findButtonDataById(ButtonDataMgr *self,int param_1)

{
  long lVar1;
  
  lVar1 = *(long *)(((unsigned char *)self) + 8);
  while( true ) {
    if (lVar1 == *(long *)(((unsigned char *)self) + 0x10)) {
      return 0;
    }
    if (*(int *)(lVar1 + 0x30) == param_1) break;
    lVar1 = lVar1 + 0x48;
  }
  return lVar1;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_findButtonDataById(0x3ae10cUL, (void *)static_cast<long (*)(ButtonDataMgr *, int)>(&WindowManager_ButtonDataMgr_findButtonDataById));
