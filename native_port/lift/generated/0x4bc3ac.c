#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// update @ 0x4bc3ac

/* CommonDialog_update() */

int __thiscall CommonDialog_update(CommonDialog *self)

{
  undefined8 uVar1;
  int iVar2;
  int iVar3;
  long *plVar4;
  Node *pNVar5;
  long lVar6;
  long lVar7;
  long lVar8;
  FLabel *pFVar9;
  ulong uVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  
  if (((unsigned char *)self)[0x269] == (unsigned char)0x0) {
    CommonDialogWindowBase_open((CommonDialogWindowBase *)self,10);
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x28), *(long **)(((unsigned char *)self) + 0x260),10);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x252) = 0x1;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x269) = 0x1;
  }
  iVar2 = CommonDialogWindowBase_update((CommonDialogWindowBase *)self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x38), *(long **)(((unsigned char *)self) + 0x260),iVar2);
  iVar3 = CommonDialogButtons_update((CommonDialogButtons *)(((unsigned char *)self) + 0x1a0),iVar2);
  if (iVar2 == 4) {
    if (*(char *)(*(long *)(((unsigned char *)self) + 8) + 0x21) == '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 8) + 0x21) = 1;
      lVar6 = *(long *)(((unsigned char *)self) + 0x290);
      lVar7 = *(long *)(((unsigned char *)self) + 0x288);
      if (lVar6 != lVar7) {
        uVar10 = 0;
        do {
          lVar11 = uVar10 * 0x10;
          lVar8 = *(long *)(lVar7 + lVar11);
          if (*(long *)(lVar8 + 0x30) == 0) {
            if ((ulong)(lVar6 - lVar7 >> 4) <= uVar10) goto LAB_004bcaf8;
            if (0 < *(int *)(lVar8 + 0x30d0)) {
              lVar12 = 0;
              lVar13 = 0x8d8;
              do {
                FLabel_setNode(*(FLabel **)(lVar8 + lVar13),*(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10))
                ;
                lVar6 = *(long *)(((unsigned char *)self) + 0x290);
                lVar7 = *(long *)(((unsigned char *)self) + 0x288);
                if ((ulong)(lVar6 - lVar7 >> 4) <= uVar10) goto LAB_004bcaf8;
                lVar8 = *(long *)(lVar7 + lVar11);
                lVar12 = lVar12 + 1;
                lVar13 = lVar13 + 0x50;
              } while (lVar12 < *(int *)(lVar8 + 0x30d0));
            }
          }
          else {
            cocos2d_Ref_retain(*(Ref **)(*(long *)(lVar8 + 0x30) + 0x48));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x290) - *(long *)(((unsigned char *)self) + 0x288) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            plVar4 = (long *)lift_icall((void *)(**(long **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x288) +
                                                                         lVar11) + 0x30) + 0x48) +
                                         0x250), *(long **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x288) +
                                                                         lVar11) + 0x30) + 0x48));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x290) - *(long *)(((unsigned char *)self) + 0x288) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            lift_icall((void *)(*plVar4 + 0x270), plVar4,*(undefined8 *)
                               (*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x288) + lVar11) + 0x30) + 0x48
                               ),1);
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x290) - *(long *)(((unsigned char *)self) + 0x288) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            lift_icall((void *)(**(long **)(*(long *)(((unsigned char *)self) + 8) + 0x10) + 0x1f8), *(long **)(*(long *)(((unsigned char *)self) + 8) + 0x10),
                       *(undefined8 *)
                        (*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x288) + lVar11) + 0x30) + 0x48));
            lVar6 = *(long *)(((unsigned char *)self) + 0x290);
            lVar7 = *(long *)(((unsigned char *)self) + 0x288);
          }
          uVar10 = (ulong)((int)uVar10 + 1);
        } while (uVar10 < (ulong)(lVar6 - lVar7 >> 4));
      }
      lVar6 = *(long *)(((unsigned char *)self) + 0x2a8);
      lVar7 = *(long *)(((unsigned char *)self) + 0x2a0);
      if (lVar6 != lVar7) {
        uVar10 = 0;
        do {
          lVar11 = uVar10 * 0x10;
          lVar8 = *(long *)(lVar7 + lVar11);
          if (*(long *)(lVar8 + 0x30) == 0) {
            if ((ulong)(lVar6 - lVar7 >> 4) <= uVar10) goto LAB_004bcaf8;
            if (0 < *(int *)(lVar8 + 0x30d0)) {
              lVar12 = 0;
              lVar13 = 0x8d8;
              do {
                FLabel_setNode(*(FLabel **)(lVar8 + lVar13),*(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10))
                ;
                lVar6 = *(long *)(((unsigned char *)self) + 0x2a8);
                lVar7 = *(long *)(((unsigned char *)self) + 0x2a0);
                if ((ulong)(lVar6 - lVar7 >> 4) <= uVar10) goto LAB_004bcaf8;
                lVar8 = *(long *)(lVar7 + lVar11);
                lVar12 = lVar12 + 1;
                lVar13 = lVar13 + 0x50;
              } while (lVar12 < *(int *)(lVar8 + 0x30d0));
            }
          }
          else {
            cocos2d_Ref_retain(*(Ref **)(*(long *)(lVar8 + 0x30) + 0x48));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x2a8) - *(long *)(((unsigned char *)self) + 0x2a0) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            plVar4 = (long *)lift_icall((void *)(**(long **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x2a0) +
                                                                         lVar11) + 0x30) + 0x48) +
                                         0x250), *(long **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x2a0) +
                                                                         lVar11) + 0x30) + 0x48));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x2a8) - *(long *)(((unsigned char *)self) + 0x2a0) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            lift_icall((void *)(*plVar4 + 0x270), plVar4,*(undefined8 *)
                               (*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x2a0) + lVar11) + 0x30) + 0x48
                               ),1);
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x2a8) - *(long *)(((unsigned char *)self) + 0x2a0) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            lift_icall((void *)(**(long **)(*(long *)(((unsigned char *)self) + 8) + 0x10) + 0x1f8), *(long **)(*(long *)(((unsigned char *)self) + 8) + 0x10),
                       *(undefined8 *)
                        (*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x2a0) + lVar11) + 0x30) + 0x48));
            lVar6 = *(long *)(((unsigned char *)self) + 0x2a8);
            lVar7 = *(long *)(((unsigned char *)self) + 0x2a0);
          }
          uVar10 = (ulong)((int)uVar10 + 1);
        } while (uVar10 < (ulong)(lVar6 - lVar7 >> 4));
      }
      if (*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18) != (ScrollModule *)0x0) {
        ScrollModule_resetScrollVal(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
        ScrollModule_resetButtonList(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
        *(undefined8 *)(((unsigned char *)self) + 0x290) = *(undefined8 *)(((unsigned char *)self) + 0x288);
        *(undefined8 *)(((unsigned char *)self) + 0x2a8) = *(undefined8 *)(((unsigned char *)self) + 0x2a0);
      }
      lVar6 = *(long *)(((unsigned char *)self) + 0x1b0);
      lVar7 = *(long *)(((unsigned char *)self) + 0x1b8);
      if (lVar7 != lVar6) {
        lVar8 = 0;
        uVar10 = 0;
        do {
          if (*(char *)(lVar6 + lVar8 + 0x15) != '\0') {
            *(undefined1 *)(*(long *)(lVar6 + lVar8) + 5) = 0;
            lVar6 = *(long *)(((unsigned char *)self) + 0x1b0);
            lVar7 = *(long *)(((unsigned char *)self) + 0x1b8);
          }
          uVar10 = uVar10 + 1;
          lVar8 = lVar8 + 0x20;
        } while (uVar10 < (ulong)(lVar7 - lVar6 >> 5));
      }
    }
  }
  else if (iVar2 == 3) {
    if (*(char *)(*(long *)(((unsigned char *)self) + 8) + 0x20) == '\0') {
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 8) + 0x20) = 1;
      *(undefined1 *)(*(long *)(((unsigned char *)self) + 8) + 0x21) = 0;
      lVar7 = *(long *)(((unsigned char *)self) + 0x290);
      lVar6 = *(long *)(((unsigned char *)self) + 0x288);
      if (lVar7 != lVar6) {
        uVar10 = 0;
        do {
          lVar11 = uVar10 * 0x10;
          lVar8 = *(long *)(lVar6 + lVar11);
          if (*(long *)(lVar8 + 0x30) == 0) {
            if ((ulong)(lVar7 - lVar6 >> 4) <= uVar10) goto LAB_004bcaf8;
            if (0 < *(int *)(lVar8 + 0x30d0)) {
              lVar12 = 0;
              lVar13 = 0x8d8;
              do {
                pFVar9 = (FLabel *)(*(FLabel **)(lVar8 + lVar13));
                pNVar5 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
                FLabel_setNode(pFVar9,pNVar5);
                lVar7 = *(long *)(((unsigned char *)self) + 0x290);
                lVar6 = *(long *)(((unsigned char *)self) + 0x288);
                if ((ulong)(lVar7 - lVar6 >> 4) <= uVar10) goto LAB_004bcaf8;
                lVar8 = *(long *)(lVar6 + lVar11);
                lVar12 = lVar12 + 1;
                lVar13 = lVar13 + 0x50;
              } while (lVar12 < *(int *)(lVar8 + 0x30d0));
            }
          }
          else {
            cocos2d_Ref_retain(*(Ref **)(*(long *)(lVar8 + 0x30) + 0x48));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x290) - *(long *)(((unsigned char *)self) + 0x288) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            plVar4 = (long *)lift_icall((void *)(**(long **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x288) +
                                                                         lVar11) + 0x30) + 0x48) +
                                         0x250), *(long **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x288) +
                                                                         lVar11) + 0x30) + 0x48));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x290) - *(long *)(((unsigned char *)self) + 0x288) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            lift_icall((void *)(*plVar4 + 0x270), plVar4,*(undefined8 *)
                               (*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x288) + lVar11) + 0x30) + 0x48
                               ),1);
            plVar4 = (long *)ScrollModule_getClipNode(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x290) - *(long *)(((unsigned char *)self) + 0x288) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            lift_icall((void *)(*plVar4 + 0x1f8), plVar4,*(undefined8 *)
                               (*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x288) + lVar11) + 0x30) + 0x48
                               ));
            lVar7 = *(long *)(((unsigned char *)self) + 0x290);
            lVar6 = *(long *)(((unsigned char *)self) + 0x288);
          }
          if ((ulong)(lVar7 - lVar6 >> 4) <= uVar10) goto LAB_004bcaf8;
          ScrollModule_addButton(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18),*(StInfoSSAE **)(lVar6 + lVar11)
                    );
          lVar7 = *(long *)(((unsigned char *)self) + 0x290);
          lVar6 = *(long *)(((unsigned char *)self) + 0x288);
          uVar10 = (ulong)((int)uVar10 + 1);
        } while (uVar10 < (ulong)(lVar7 - lVar6 >> 4));
      }
      lVar6 = *(long *)(((unsigned char *)self) + 0x2a8);
      lVar7 = *(long *)(((unsigned char *)self) + 0x2a0);
      if (lVar6 != lVar7) {
        uVar10 = 0;
        do {
          lVar11 = uVar10 * 0x10;
          lVar8 = *(long *)(lVar7 + lVar11);
          if (*(long *)(lVar8 + 0x30) == 0) {
            if ((ulong)(lVar6 - lVar7 >> 4) <= uVar10) goto LAB_004bcaf8;
            if (0 < *(int *)(lVar8 + 0x30d0)) {
              lVar12 = 0;
              lVar13 = 0x8d8;
              do {
                pFVar9 = (FLabel *)(*(FLabel **)(lVar8 + lVar13));
                pNVar5 = (Node *)ScrollModule_getClipNode(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
                FLabel_setNode(pFVar9,pNVar5);
                lVar6 = *(long *)(((unsigned char *)self) + 0x2a8);
                lVar7 = *(long *)(((unsigned char *)self) + 0x2a0);
                if ((ulong)(lVar6 - lVar7 >> 4) <= uVar10) goto LAB_004bcaf8;
                lVar8 = *(long *)(lVar7 + lVar11);
                lVar12 = lVar12 + 1;
                lVar13 = lVar13 + 0x50;
              } while (lVar12 < *(int *)(lVar8 + 0x30d0));
            }
          }
          else {
            cocos2d_Ref_retain(*(Ref **)(*(long *)(lVar8 + 0x30) + 0x48));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x2a8) - *(long *)(((unsigned char *)self) + 0x2a0) >> 4) <= uVar10) {
LAB_004bcaf8:
                    /* WARNING: Subroutine does not return */
              FUN_003ea158("vector");
            }
            plVar4 = (long *)lift_icall((void *)(**(long **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x2a0) +
                                                                         lVar11) + 0x30) + 0x48) +
                                         0x250), *(long **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x2a0) +
                                                                         lVar11) + 0x30) + 0x48));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x2a8) - *(long *)(((unsigned char *)self) + 0x2a0) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            lift_icall((void *)(*plVar4 + 0x270), plVar4,*(undefined8 *)
                               (*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x2a0) + lVar11) + 0x30) + 0x48
                               ),1);
            plVar4 = (long *)ScrollModule_getClipNode(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x2a8) - *(long *)(((unsigned char *)self) + 0x2a0) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            lift_icall((void *)(*plVar4 + 0x1f8), plVar4,*(undefined8 *)
                               (*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x2a0) + lVar11) + 0x30) + 0x48
                               ));
            if ((ulong)(*(long *)(((unsigned char *)self) + 0x2a8) - *(long *)(((unsigned char *)self) + 0x2a0) >> 4) <= uVar10)
            goto LAB_004bcaf8;
            cocos2d_Node_scheduleUpdate(*(Node **)(*(long *)(*(long *)(*(long *)(((unsigned char *)self) + 0x2a0) + lVar11) + 0x30) +
                                 0x48));
            lVar6 = *(long *)(((unsigned char *)self) + 0x2a8);
            lVar7 = *(long *)(((unsigned char *)self) + 0x2a0);
          }
          uVar10 = (ulong)((int)uVar10 + 1);
        } while (uVar10 < (ulong)(lVar6 - lVar7 >> 4));
      }
      lVar6 = *(long *)(((unsigned char *)self) + 0x1b0);
      lVar7 = *(long *)(((unsigned char *)self) + 0x1b8);
      if (lVar7 != lVar6) {
        lVar8 = 0;
        uVar10 = 0;
        do {
          if (*(char *)(lVar6 + lVar8 + 0x15) != '\0') {
            *(undefined2 *)(*(long *)(lVar6 + lVar8) + 5) = 0x101;
            lVar6 = *(long *)(((unsigned char *)self) + 0x1b0);
            lVar7 = *(long *)(((unsigned char *)self) + 0x1b8);
          }
          uVar10 = uVar10 + 1;
          lVar8 = lVar8 + 0x20;
        } while (uVar10 < (ulong)(lVar7 - lVar6 >> 5));
      }
    }
    if (*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18) != (ScrollModule *)0x0) {
      ScrollModule_update(*(ScrollModule **)(*(long *)(((unsigned char *)self) + 8) + 0x18));
    }
    uVar1 = (decltype(uVar1))lift_load(&DAT_009e8660, 0, 8);
    if ((-1 < iVar3) && (((unsigned char *)self)[0x268] != (unsigned char)0x0)) {
      *(undefined4 *)self = 4;
      *(undefined8 *)(((unsigned char *)self) + 0x3c) = uVar1;
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x30), *(long **)(((unsigned char *)self) + 0x260),10);
      *(unsigned char *)((char *)((unsigned char *)self) + 0x250) = 0x0;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x252) = 0x0;
    }
  }
  return iVar3;
}


static lift_fn_register lift_reg_CommonDialog_update(0x3bc3acUL, (void *)static_cast<int (*)(CommonDialog *)>(&CommonDialog_update));
