#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateDisp @ 0x445618

/* CChrSlot_updateDisp() */

void __thiscall CChrSlot_updateDisp(CChrSlot *self)

{
  if (((unsigned char *)self)[0x34] == (unsigned char)0x0) {
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x18),true);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x20),false);
  }
  else {
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x18),false);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x20),true);
    CSprSSBP_StInfoSSAE_SetColor(*(StInfoSSAE **)(((unsigned char *)self) + 0x20),-0x7f7f80);
  }
  CSprSSBP_StInfoSSAE_SetColor(*(StInfoSSAE **)(((unsigned char *)self) + 0x18),-1);
  CSprSSBP_StInfoSSAE_SetColor(*(StInfoSSAE **)(((unsigned char *)self) + 0x20),-1);
  if (((unsigned char *)self)[0x36] == (unsigned char)0x0) {
    return;
  }
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x18),false);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x20),false);
  return;
}


static lift_fn_register lift_reg_CChrSlot_updateDisp(0x345618UL, (void *)static_cast<void (*)(CChrSlot *)>(&CChrSlot_updateDisp));
