#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Action @ 0x438d24

/* CMenuOptionHelp_Action() */

void __thiscall CMenuOptionHelp_Action(CMenuOptionHelp *self)

{
  ulong uVar1;
  long *plVar2;
  CMenuOptionPropHelp *this_00;
  int iVar3;
  
  uVar1 = (decltype(uVar1))CMenuBase_basicAction((CMenuBase *)self);
  if ((uVar1 & 1) == 0) {
    return;
  }
  if (((unsigned char *)self)[0x4c] == (unsigned char)0x0) {
    return;
  }
  if (((unsigned char *)self)[0xd0] == (unsigned char)0x0) {
    if (*(long **)(((unsigned char *)self) + 0xc0) != (long *)0x0) {
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xc0) + 0x18), *(long **)(((unsigned char *)self) + 0xc0));
      plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0xc0));
      if (*(char *)((long)plVar2 + 0x4c) == '\0') {
        *(unsigned char *)((char *)((unsigned char *)self) + 0xd1) = 0x1;
      }
      if ((1.0 <= *(float *)(plVar2 + 10)) && (2 < *(int *)((long)plVar2 + 0x5c))) {
        lift_icall((void *)(*plVar2 + 8));
        *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
        goto LAB_00438e38;
      }
    }
    if (*(long **)(((unsigned char *)self) + 200) == (long *)0x0) {
      return;
    }
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 200) + 0x18), *(long **)(((unsigned char *)self) + 200));
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 200));
    if (*(char *)((long)plVar2 + 0x4c) == '\0') {
      *(unsigned char *)((char *)((unsigned char *)self) + 0xd1) = 0x1;
    }
    if (*(float *)(plVar2 + 10) < 1.0) {
      return;
    }
    if (*(int *)((long)plVar2 + 0x5c) < 3) {
      return;
    }
    lift_icall((void *)(*plVar2 + 8));
    *(undefined8 *)(((unsigned char *)self) + 200) = 0;
LAB_00438e38:
    *(unsigned char *)((char *)((unsigned char *)self) + 0xd0) = 0x1;
    return;
  }
  uVar1 = (decltype(uVar1))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x68));
  if (((uVar1 & 1) != 0) || (uVar1 = (decltype(uVar1))CMenuManager_IsButtonCancel(), (uVar1 & 1) != 0)) {
    CMenuManager_SoundPlay(1);
    if (*(float *)(((unsigned char *)self) + 0x50) == 0.0) {
      *(undefined4 *)(((unsigned char *)self) + 0x50) = 0x3dcccccd;
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0x4c) = 0x0;
    goto LAB_00438eb0;
  }
  uVar1 = (decltype(uVar1))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x78));
  if ((uVar1 & 1) == 0) {
    uVar1 = (decltype(uVar1))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x80));
    if ((uVar1 & 1) != 0) {
      iVar3 = 1;
      goto LAB_00438e68;
    }
    uVar1 = (decltype(uVar1))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x88));
    if ((uVar1 & 1) == 0) {
      uVar1 = (decltype(uVar1))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x90));
      if ((uVar1 & 1) == 0) {
        uVar1 = (decltype(uVar1))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0x98));
        if ((uVar1 & 1) == 0) {
          uVar1 = (decltype(uVar1))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0xa0));
          if ((uVar1 & 1) == 0) {
            uVar1 = (decltype(uVar1))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0xa8));
            if ((uVar1 & 1) == 0) {
              uVar1 = (decltype(uVar1))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(((unsigned char *)self) + 0xb0));
              if ((uVar1 & 1) == 0) {
                return;
              }
              iVar3 = 7;
              goto LAB_00438ee8;
            }
            iVar3 = 6;
          }
          else {
            iVar3 = 5;
          }
        }
        else {
          iVar3 = 4;
        }
        goto LAB_00438e68;
      }
      iVar3 = 3;
    }
    else {
      iVar3 = 2;
    }
LAB_00438ee8:
    CMenuManager_SoundPlay(0);
    this_00 = (CMenuOptionPropHelp *)(lift_new(0xb0));
                    /* try { // try from 00438efc to 00438f07 has its CatchHandler @ 00438f60 */
    CMenuOptionInnerHelp_CMenuOptionInnerHelp((CMenuOptionInnerHelp *)this_00,iVar3,0);
    *(CMenuOptionPropHelp **)(((unsigned char *)self) + 200) = this_00;
  }
  else {
    iVar3 = 0;
LAB_00438e68:
    CMenuManager_SoundPlay(0);
    this_00 = (CMenuOptionPropHelp *)(lift_new(0x118));
                    /* try { // try from 00438e7c to 00438e83 has its CatchHandler @ 00438f64 */
    CMenuOptionPropHelp_CMenuOptionPropHelp(this_00,iVar3);
    *(CMenuOptionPropHelp **)(((unsigned char *)self) + 0xc0) = this_00;
  }
  *(undefined4 *)(((unsigned char *)this_00) + 0x54) = 0;
  if (*(float *)(((unsigned char *)this_00) + 0x50) == 1.0) {
    *(undefined4 *)(((unsigned char *)this_00) + 0x50) = 0x3f666666;
  }
  ((unsigned char *)this_00)[0x4c] = (unsigned char)0x1;
LAB_00438eb0:
  *(undefined2 *)(((unsigned char *)self) + 0xd0) = 0;
  return;
}


static lift_fn_register lift_reg_CMenuOptionHelp_Action(0x338d24UL, (void *)static_cast<void (*)(CMenuOptionHelp *)>(&CMenuOptionHelp_Action));
