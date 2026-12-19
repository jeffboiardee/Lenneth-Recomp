#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateAlpha @ 0x4af054

/* WindowManager_WINDOW_DATA_updateAlpha() */

void __thiscall WindowManager_WINDOW_DATA_updateAlpha(WINDOW_DATA *self)

{
  int iVar1;
  int iVar2;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0xf4);
  iVar2 = *(int *)(((unsigned char *)self) + 0xf8);
  if (iVar1 < 3) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x10) + 0x480), *(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x10),iVar2);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x18) + 0x480), *(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x18),iVar2);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x20) + 0x480), *(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x20),iVar2);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x28) + 0x480), *(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x28),iVar2);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x30) + 0x480), *(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x30),iVar2);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x38) + 0x480), *(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x38),iVar2);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x40) + 0x480), *(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x40),iVar2);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x48) + 0x480), *(long **)(((unsigned char *)self) + (long)iVar1 * 0x40 + 0x48),iVar2);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xd0) + 0x480), *(long **)(((unsigned char *)self) + 0xd0),iVar2);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xd8) + 0x480), *(long **)(((unsigned char *)self) + 0xd8),(long)(((float)iVar2 / 255.0) * 96.0));
  }
  WindowManager_ButtonDataMgr_setUpdateAlpha((ButtonDataMgr *)(((unsigned char *)self) + 0x108),iVar2);
  return;
}


static lift_fn_register lift_reg_WindowManager_WINDOW_DATA_updateAlpha(0x3af054UL, (void *)static_cast<void (*)(WINDOW_DATA *)>(&WindowManager_WINDOW_DATA_updateAlpha));
