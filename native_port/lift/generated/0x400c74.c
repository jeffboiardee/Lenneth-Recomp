#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeSEGamePan @ 0x400c74

/* fine_lib_Lib_CRISoundManager_changeSEGamePan(int, int) */

void __thiscall
fine_lib_Lib_CRISoundManager_changeSEGamePan(Lib_CRISoundManager *self,int param_1,int param_2)

{
  int iVar1;
  Lib_CRISoundManager *pLVar2;
  
  if ((uint)param_1 < 0x10) {
    pLVar2 = (Lib_CRISoundManager *)(((unsigned char *)self) + (long)param_1 * 8 + 0xa0);
    criAtomExPlayer_SetPan3dAngle
              ((float)(int)(((param_2 & 0xffU) * 0xb4 >> 7) - 0x5a),*(undefined8 *)pLVar2);
    iVar1 = criAtomExPlayer_GetStatus(*(undefined8 *)pLVar2);
    if (iVar1 - 1U < 2) {
      criAtomExPlayer_UpdateAll(*(undefined8 *)pLVar2);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRISoundManager_changeSEGamePan(0x300c74UL, (void *)static_cast<void (*)(Lib_CRISoundManager *, int, int)>(&fine_lib_Lib_CRISoundManager_changeSEGamePan));
