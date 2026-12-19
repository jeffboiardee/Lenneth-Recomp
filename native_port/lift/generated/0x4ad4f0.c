#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x4ad4f0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* WindowManager_ButtonDataMgr_init(ScrollModule*, unsigned int) */

void __thiscall
WindowManager_ButtonDataMgr_init(ButtonDataMgr *self,ScrollModule *param_1,uint param_2)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  *(ScrollModule **)self = param_1;
  if (param_2 != 0) {
    std::
    vector<WindowManager::BUTTON_DATA,std::allocator<WindowManager::BUTTON_DATA>>::reserve
              ((void
                *)(((unsigned char *)self) + 8),(ulong)param_2);
  }
  uVar2 = (decltype(uVar2))lift_load(&_UNK_009e52d8, 0, 8);
  uVar1 = (decltype(uVar1))lift_load(&_DAT_009e52d0, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = uVar1;
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_init(0x3ad4f0UL, (void *)static_cast<void (*)(ButtonDataMgr *, ScrollModule *, uint)>(&WindowManager_ButtonDataMgr_init));
