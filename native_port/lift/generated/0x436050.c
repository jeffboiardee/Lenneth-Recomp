#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AdjustItemInfo @ 0x436050

/* CDLCBoard_AdjustItemInfo(StItemInfo*, void*) */

void __thiscall CDLCBoard_AdjustItemInfo(CDLCBoard *self,StItemInfo *param_1,void *param_2)

{
  if (param_1 == (StItemInfo *)0x0) {
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),false);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),false);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),false);
    return;
  }
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),true);
  ScrollModule_addButton(param_2,*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),true);
  ScrollModule_addButton(param_2,*(StInfoSSAE **)(((unsigned char *)self) + 0x70));
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),true);
  ScrollModule_addButton(param_2,*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  *(StItemInfo **)(((unsigned char *)self) + 0x88) = param_1;
  if (*(int *)(((unsigned char *)param_1) + 0x18) == 0) {
    CSprSSBP_StInfoSSAE_SetAutoButtonAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),1,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x70) + 5) = 0x101;
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x68) + 5) = 0;
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),false);
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),1,false);
    CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),false);
  }
  else {
    ((unsigned char *)self)[0x84] = (unsigned char)(*(int *)(((unsigned char *)param_1) + 0x1c) != 0);
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),2,false);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x70) + 5) = 0;
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x70),false);
    CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),0,false);
    CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),false);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),true);
    *(undefined2 *)(*(long *)(((unsigned char *)self) + 0x68) + 5) = 0x101;
    if (((unsigned char *)self)[0x84] == (unsigned char)0x0) {
      CSprSSBP_StInfoSSAE_PlayReverse(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),0,false);
    }
    else {
      CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),false);
    }
    CSprSSBP_StInfoSSAE_SetFrame(*(StInfoSSAE **)(((unsigned char *)self) + 0x68),10);
  }
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x78),true);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x78),(char *)0x0,"%s",*(undefined8 *)param_1);
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x78),(char *)0x1,"%s",*(undefined8 *)(((unsigned char *)param_1) + 8));
  CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x78),(char *)0x2,"%s",*(undefined8 *)(((unsigned char *)param_1) + 0x10));
  return;
}


static lift_fn_register lift_reg_CDLCBoard_AdjustItemInfo(0x336050UL, (void *)static_cast<void (*)(CDLCBoard *, StItemInfo *, void *)>(&CDLCBoard_AdjustItemInfo));
