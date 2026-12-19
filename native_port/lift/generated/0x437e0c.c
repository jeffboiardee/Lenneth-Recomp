#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateAnime @ 0x437e0c

/* CMenuOptionEnv_updateAnime(bool) */

void __thiscall CMenuOptionEnv_updateAnime(CMenuOptionEnv *self,bool param_1)

{
  CMenuOptionEnv *pCVar1;
  StInfoSSAE *pSVar2;
  
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x218),(char *)0x3,"%d",(ulong)*(uint *)(((unsigned char *)self) + 0x278));
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x220),(char *)0x3,"%d",(ulong)*(uint *)(((unsigned char *)self) + 0x27c));
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x228),(char *)0x3,"%d",(ulong)*(uint *)(((unsigned char *)self) + 0x280));
  CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x1d8),100 - *(int *)(((unsigned char *)self) + 0x278));
  CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x1e0),100 - *(int *)(((unsigned char *)self) + 0x27c));
  pCVar1 = (CMenuOptionEnv *)
           CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x1e8),100 - *(int *)(((unsigned char *)self) + 0x280));
  pCVar1 = (CMenuOptionEnv *)
           CMenuOptionEnv_AdjustToggle(pCVar1,(StInfoSSAE **)(((unsigned char *)self) + 0x2b0),3 - *(int *)(((unsigned char *)self) + 0x290),param_1);
  CMenuOptionEnv_AdjustToggle(pCVar1,(StInfoSSAE **)(((unsigned char *)self) + 0x298),*(int *)(((unsigned char *)self) + 0x284),param_1);
  if (*(int *)(((unsigned char *)self) + 0x288) == 0) {
    CSprSSBP_StInfoSSAE_PlayReverse(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c8),0,false);
    if (!param_1) goto LAB_00437f00;
    pSVar2 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x1d0));
  }
  else {
    CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c8),false);
    if (!param_1) goto LAB_00437f00;
    pSVar2 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c8));
  }
  CSprSSBP_StInfoSSAE_SetFrame(pSVar2,10);
LAB_00437f00:
  if (*(int *)(((unsigned char *)self) + 0x28c) == 0) {
    CSprSSBP_StInfoSSAE_PlayReverse(*(StInfoSSAE **)(((unsigned char *)self) + 0x1d0),0,false);
    if (!param_1) {
      return;
    }
    pSVar2 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x1d0));
  }
  else {
    CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x1d0),false);
    if (!param_1) {
      return;
    }
    pSVar2 = (StInfoSSAE *)(*(StInfoSSAE **)(((unsigned char *)self) + 0x1c8));
  }
  CSprSSBP_StInfoSSAE_SetFrame(pSVar2,10);
  return;
}


static lift_fn_register lift_reg_CMenuOptionEnv_updateAnime(0x337e0cUL, (void *)static_cast<void (*)(CMenuOptionEnv *, bool)>(&CMenuOptionEnv_updateAnime));
