#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// update @ 0x4bbe08

/* CommonDialogButtons_update(CommonDialogWindowBase::WINDOW_STATE) */

undefined4 __thiscall CommonDialogButtons_update(CommonDialogButtons *self,uint param_2)

{
  int iVar1;
  ulong uVar2;
  ulong uVar3;
  long lVar4;
  long lVar5;
  
  if (((5 < param_2) || ((1 << (ulong)(param_2 & 0x1f) & 0x23U) == 0)) &&
     (((unsigned char *)self)[0xb2] != (unsigned char)0x0)) {
    CSprSSBP_Action(*(CSprSSBP **)(((unsigned char *)self) + 8));
    CSprSSBP_Draw(*(CSprSSBP **)(((unsigned char *)self) + 8));
    lVar4 = *(long *)(((unsigned char *)self) + 0x10);
    lVar5 = *(long *)(((unsigned char *)self) + 0x18);
    if (lVar5 != lVar4) {
      if ((-1 < *(int *)(((unsigned char *)self) + 0xac)) && (((unsigned char *)self)[0xb0] != (unsigned char)0x0)) {
        lVar4 = lVar4 + (long)*(int *)(((unsigned char *)self) + 0xac) * 0x20;
        *(undefined4 *)(((unsigned char *)self) + 0xa8) = *(undefined4 *)(lVar4 + 8);
        return *(undefined4 *)(lVar4 + 8);
      }
      if (*(int *)(((unsigned char *)self) + 0xb4) != -1) {
        uVar2 = (decltype(uVar2))CMenuManager_IsButtonCancel();
        if ((uVar2 & 1) != 0) {
          return *(undefined4 *)(((unsigned char *)self) + 0xb4);
        }
        lVar4 = *(long *)(((unsigned char *)self) + 0x10);
        lVar5 = *(long *)(((unsigned char *)self) + 0x18);
      }
      if (lVar5 != lVar4) {
        uVar2 = 0;
        lVar5 = 0x1c;
        do {
          iVar1 = *(int *)(lVar4 + lVar5 + -0x10);
          if (iVar1 == 1) {
            uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsTouch(*(StInfoSSAE **)(lVar4 + lVar5 + -0x1c),(StSprVec *)0x0);
            if (((uVar3 & 1) != 0) ||
               (uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + 0x10) + lVar5 + -0x1c)),
               (uVar3 & 1) != 0)) {
              *(int *)(*(long *)(((unsigned char *)self) + 0x10) + lVar5 + -4) =
                   *(int *)(*(long *)(((unsigned char *)self) + 0x10) + lVar5 + -4) + 1;
              lVar4 = *(long *)(((unsigned char *)self) + 0x10);
              if (*(int *)(lVar4 + lVar5 + -4) < 6) {
                if (*(char *)(lVar4 + lVar5) != '\0') {
                  return 0xffffffff;
                }
                uVar2 = (decltype(uVar2))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(lVar4 + lVar5 + -0x1c));
                if ((uVar2 & 1) == 0) {
                  return 0xffffffff;
                }
                lVar4 = *(long *)(((unsigned char *)self) + 0x10);
              }
              *(undefined1 *)(lVar4 + lVar5) = 1;
              *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x10) + lVar5 + -4) = 0;
              goto LAB_004bbf98;
            }
            *(undefined1 *)(*(long *)(((unsigned char *)self) + 0x10) + lVar5) = 0;
            *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x10) + lVar5 + -4) = 0;
          }
          else if ((iVar1 == 0) &&
                  (uVar3 = (decltype(uVar3))CSprSSBP_StInfoSSAE_IsRelease(*(StInfoSSAE **)(lVar4 + lVar5 + -0x1c)),
                  (uVar3 & 1) != 0)) {
            CMenuManager_SoundPlay(*(int *)(*(long *)(((unsigned char *)self) + 0x10) + lVar5 + -0xc));
LAB_004bbf98:
            *(undefined4 *)(((unsigned char *)self) + 0xa8) = *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x10) + lVar5 + -0x14);
            return *(undefined4 *)(*(long *)(((unsigned char *)self) + 0x10) + lVar5 + -0x14);
          }
          lVar4 = *(long *)(((unsigned char *)self) + 0x10);
          uVar2 = uVar2 + 1;
          lVar5 = lVar5 + 0x20;
          if ((ulong)(*(long *)(((unsigned char *)self) + 0x18) - lVar4 >> 5) <= uVar2) {
            return 0xffffffff;
          }
        } while( true );
      }
    }
  }
  return 0xffffffff;
}


static lift_fn_register lift_reg_CommonDialogButtons_update(0x3bbe08UL, (void *)static_cast<undefined4 (*)(CommonDialogButtons *, uint)>(&CommonDialogButtons_update));
