#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addFade @ 0x40048c

/* fine_lib_Lib_CRISoundManager_addFade(int, CriAtomExFaderConfigTag*, void*, int) */

void __thiscall
fine_lib_Lib_CRISoundManager_addFade(Lib_CRISoundManager *self,int param_1,CriAtomExFaderConfigTag *param_2,void *param_3,
          int param_4)

{
  if ((uint)param_1 < 4) {
    criAtomExPlayer_AttachFader(*(undefined8 *)(((unsigned char *)self) + (long)param_1 * 8),param_2,param_3,param_4);
    return;
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRISoundManager_addFade(0x30048cUL, (void *)static_cast<void (*)(Lib_CRISoundManager *, int, CriAtomExFaderConfigTag *, void *, int)>(&fine_lib_Lib_CRISoundManager_addFade));
