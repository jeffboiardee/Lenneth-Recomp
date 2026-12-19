#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// motionBlendPlay @ 0x4087e8

/* ss_Player_motionBlendPlay(lift_string const&, int, int, float) */

void __thiscall
ss_Player_motionBlendPlay(Player *self,void *param_1,int param_2,int param_3,float param_4)

{
  ulong uVar1;
  undefined8 uVar2;
  int iVar3;
  
  uVar1 = (ulong)(((unsigned char *)self)[0x500] >> 1);
  if ((((unsigned char *)self)[0x500] & 1) != 0) {
    uVar1 = *(ulong *)(((unsigned char *)self) + 0x508);
  }
  if (uVar1 != 0) {
    if (*(long *)(((unsigned char *)self) + 0x17b0) == 0) {
      uVar2 = (decltype(uVar2))ss_Player_create((ResourceManager *)0x0);
      *(undefined8 *)(((unsigned char *)self) + 0x17b0) = uVar2;
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1f8), self,uVar2);
    }
    iVar3 = *(int *)(((unsigned char *)self) + 0x54c);
    if (0 < iVar3) {
      iVar3 = iVar3 - *(int *)(((unsigned char *)self) + 0x550);
    }
    ss_Player_setData(*(Player **)(((unsigned char *)self) + 0x17b0),(void *)(((unsigned char *)self) + 0x4e8));
    ss_Player_play(*(Player **)(((unsigned char *)self) + 0x17b0),(void *)(((unsigned char *)self) + 0x500),iVar3,
         (int)*(float *)(((unsigned char *)self) + 0x544));
    *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x17b0) + 0x548) = *(undefined4 *)(((unsigned char *)self) + 0x548);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x17b0) + 0x160), *(long **)(((unsigned char *)self) + 0x17b0),0);
    if ((0 < *(int *)(((unsigned char *)self) + 0x54c)) && (*(int *)(((unsigned char *)self) + 0x54c) == *(int *)(((unsigned char *)self) + 0x550))) {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x17b0) + 0x555) = 1;
    }
    *(undefined4 *)(((unsigned char *)self) + 0x17b8) = 0;
    *(float *)(((unsigned char *)self) + 0x17bc) = param_4;
  }
  ss_Player_play(self,param_1,param_2,param_3);
  return;
}


static lift_fn_register lift_reg_ss_Player_motionBlendPlay(0x3087e8UL, (void *)static_cast<void (*)(Player *, void *, int, int, float)>(&ss_Player_motionBlendPlay));
