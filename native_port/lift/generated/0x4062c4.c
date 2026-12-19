#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// play @ 0x4062c4

/* ss_Player_play(AnimeRef*, int, int) */

void __thiscall ss_Player_play__0x4062c4(Player *self,AnimeRef *param_1,int param_2,int param_3)

{
  short sVar1;
  float fVar2;
  
  if (*(AnimeRef **)(((unsigned char *)self) + 0x518) != param_1) {
    *(AnimeRef **)(((unsigned char *)self) + 0x518) = param_1;
    ss_Player_allocParts(self,(int)*(short *)(*(long *)(((unsigned char *)param_1) + 0x38) + 0xc),false);
    ss_Player_setPartsParentage(self);
    param_1 = *(AnimeRef **)(((unsigned char *)self) + 0x518);
  }
  fVar2 = (float)param_3;
  *(undefined4 *)(((unsigned char *)self) + 0x548) = 0x3f800000;
  *(int *)(((unsigned char *)self) + 0x54c) = param_2;
  *(float *)(((unsigned char *)self) + 0x544) = fVar2;
  *(undefined8 *)(((unsigned char *)self) + 0x550) = 0x101000100000000;
  *(undefined4 *)(((unsigned char *)self) + 0x55c) = 0xffffffff;
  sVar1 = *(short *)(*(long *)(((unsigned char *)param_1) + 0x30) + 0x16);
  *(undefined4 *)(((unsigned char *)self) + 0x17c0) = 0xffffffff;
  *(int *)(((unsigned char *)self) + 6000) = (int)sVar1;
  if ((int)fVar2 < -1) {
    fVar2 = -1.0;
    *(undefined4 *)(((unsigned char *)self) + 0x544) = 0xbf800000;
  }
  *(undefined4 *)(((unsigned char *)self) + 0x17c4) = 0xffffffff;
  ss_Player_setFrame(self,(int)fVar2,0.0);
  return;
}


static lift_fn_register lift_reg_ss_Player_play(0x3062c4UL, (void *)static_cast<void (*)(Player *, AnimeRef *, int, int)>(&ss_Player_play__0x4062c4));
