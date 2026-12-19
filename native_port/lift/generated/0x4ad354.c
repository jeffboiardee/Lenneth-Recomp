#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ButtonDataMgr @ 0x4ad354

/* WindowManager_ButtonDataMgr_ButtonDataMgr() */

void __thiscall WindowManager_ButtonDataMgr_ButtonDataMgr(ButtonDataMgr *self)

{
  *(undefined8 *)(((unsigned char *)self) + 0x24) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x1c) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x2c) = 0xffffffff;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x0;
  return;
}


static lift_fn_register lift_reg_WindowManager_ButtonDataMgr_ButtonDataMgr(0x3ad354UL, (void *)static_cast<void (*)(ButtonDataMgr *)>(&WindowManager_ButtonDataMgr_ButtonDataMgr));
