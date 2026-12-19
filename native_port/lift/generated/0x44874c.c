#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Start @ 0x44874c

/* CUISpecialScreen_Start() */

void __thiscall CUISpecialScreen_Start(CUISpecialScreen *self)

{
  *(unsigned char *)((char *)((unsigned char *)self) + 0x94) = 0x0;
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x30),true);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x30),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x38),true);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x38),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x40),true);
  CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x40),false);
  return;
}


static lift_fn_register lift_reg_CUISpecialScreen_Start(0x34874cUL, (void *)static_cast<void (*)(CUISpecialScreen *)>(&CUISpecialScreen_Start));
