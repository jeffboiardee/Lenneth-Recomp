#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeSEGameVolume @ 0x400bfc

/* WARNING: Removing unreachable block (ram,0x00400c34) */
/* fine_lib_Lib_CRISoundManager_changeSEGameVolume(int, int, int, int, int) */

void fine_lib_Lib_CRISoundManager_changeSEGameVolume(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  undefined8 *puVar2;
  float fVar3;
  
  if ((uint)param_2 < 0x10) {
    puVar2 = (undefined8 *)((ulong)(uint)param_1 + (long)param_2 * 8 + 0xa0);
    fVar3 = (float)(param_4 + param_3) * 0.00012207031;
    fVar3 = fVar3 + fVar3;
    if (fVar3 <= 0.0) {
      fVar3 = 0.0;
    }
    criAtomExPlayer_SetVolume(fVar3,*puVar2);
    iVar1 = criAtomExPlayer_GetStatus(*puVar2);
    if (iVar1 - 1U < 2) {
      criAtomExPlayer_UpdateAll(*puVar2);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRISoundManager_changeSEGameVolume(0x300bfcUL, (void *)static_cast<void (*)(int, int, int, int, int)>(&fine_lib_Lib_CRISoundManager_changeSEGameVolume));
