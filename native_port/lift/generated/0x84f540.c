#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x84f540

/* cocos2d_Timer_update(float) */

void __thiscall cocos2d_Timer_update(Timer *self,float param_1)

{
  int iVar1;
  float fVar2;
  float fVar3;
  
  if (*(float *)(((unsigned char *)self) + 0x18) == -1.0) {
    *(undefined4 *)(((unsigned char *)self) + 0x18) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x20) = 0;
  }
  else {
    fVar3 = *(float *)(((unsigned char *)self) + 0x18) + param_1;
    *(float *)(((unsigned char *)self) + 0x18) = fVar3;
    if (((unsigned char *)self)[0x1d] != (unsigned char)0x0) {
      if (fVar3 < *(float *)(((unsigned char *)self) + 0x28)) {
        return;
      }
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x10), self);
      iVar1 = *(int *)(((unsigned char *)self) + 0x20);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x1d) = 0x0;
      fVar3 = *(float *)(((unsigned char *)self) + 0x18) - *(float *)(((unsigned char *)self) + 0x28);
      *(float *)(((unsigned char *)self) + 0x18) = fVar3;
      *(uint *)(((unsigned char *)self) + 0x20) = iVar1 + 1U;
      if ((((unsigned char *)self)[0x1c] == (unsigned char)0x0) && (*(uint *)(((unsigned char *)self) + 0x24) < iVar1 + 1U)) {
LAB_0084f644:
                    /* WARNING: Could not recover jumptable at 0x0084f65c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        lift_icall((void *)(*(long *)((unsigned char *)self) + 0x18), self);
        return;
      }
    }
    fVar2 = *(float *)(((unsigned char *)self) + 0x2c);
    if (*(float *)(((unsigned char *)self) + 0x2c) <= 0.0) {
      fVar2 = fVar3;
    }
    do {
      if (fVar3 < fVar2) {
        return;
      }
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x10), fVar2,self);
      iVar1 = *(int *)(((unsigned char *)self) + 0x20);
      fVar3 = *(float *)(((unsigned char *)self) + 0x18) - fVar2;
      *(float *)(((unsigned char *)self) + 0x18) = fVar3;
      *(uint *)(((unsigned char *)self) + 0x20) = iVar1 + 1U;
      if ((((unsigned char *)self)[0x1c] == (unsigned char)0x0) && (*(uint *)(((unsigned char *)self) + 0x24) < iVar1 + 1U)) goto LAB_0084f644;
    } while (0.0 < fVar3);
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Timer_update(0x74f540UL, (void *)static_cast<void (*)(Timer *, float)>(&cocos2d_Timer_update));
