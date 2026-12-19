#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// releaseResourceManager @ 0x4058d0

/* ss_Player_releaseResourceManager() */

void __thiscall ss_Player_releaseResourceManager(Player *self)

{
  if (*(Ref **)(((unsigned char *)self) + 0x4d8) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x4d8));
    *(undefined8 *)(((unsigned char *)self) + 0x4d8) = 0;
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_releaseResourceManager(0x3058d0UL, (void *)static_cast<void (*)(Player *)>(&ss_Player_releaseResourceManager));
