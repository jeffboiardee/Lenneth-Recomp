#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resumeEventListenersForTarget @ 0x8415c0

/* cocos2d_EventDispatcher_resumeEventListenersForTarget(cocos2d::Node*, bool) */

void __thiscall
cocos2d_EventDispatcher_resumeEventListenersForTarget(EventDispatcher *self,Node *param_1,bool param_2)

{
  long *plVar1;
  undefined8 *puVar2;
  ulong uVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  long *plVar8;
  ulong uVar9;
  undefined8 *puVar10;
  undefined2 uVar11;
  undefined8 uVar12;
  
  uVar4 = *(ulong *)(((unsigned char *)self) + 0x68);
  if (uVar4 != 0) {
    uVar5 = ((ulong)(uint)((int)(long)param_1 << 3) + 8 ^ (ulong)param_1 >> 0x20) * -0x622015f714c7d297;
    uVar12 = (decltype(uVar12))CONCAT17(POPCOUNT((char)(uVar4 >> 0x38)),
                      CONCAT16(POPCOUNT((char)(uVar4 >> 0x30)),
                               CONCAT15(POPCOUNT((char)(uVar4 >> 0x28)),
                                        CONCAT14(POPCOUNT((char)(uVar4 >> 0x20)),
                                                 CONCAT13(POPCOUNT((char)(uVar4 >> 0x18)),
                                                          CONCAT12(POPCOUNT((char)(uVar4 >> 0x10)),
                                                                   CONCAT11(POPCOUNT((char)(uVar4 >>
                                                                                           8)),
                                                                            POPCOUNT((char)uVar4))))
                                                ))));
    uVar11 = (decltype(uVar11))NEON_uaddlv(uVar12,1);
    uVar6 = (uVar5 ^ (ulong)param_1 >> 0x20 ^ uVar5 >> 0x2f) * -0x622015f714c7d297;
    uVar5 = (decltype(uVar5))CONCAT62((int6)((ulong)uVar12 >> 0x10),uVar11) & 0xffffffff;
    uVar6 = (uVar6 ^ uVar6 >> 0x2f) * -0x622015f714c7d297;
    if (uVar5 < 2) {
      uVar7 = uVar4 - 1 & uVar6;
    }
    else {
      uVar7 = uVar6;
      if (uVar4 <= uVar6) {
        uVar7 = 0;
        if (uVar4 != 0) {
          uVar7 = uVar6 / uVar4;
        }
        uVar7 = uVar6 - uVar7 * uVar4;
      }
    }
    plVar8 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x60) + uVar7 * 8));
    if ((plVar8 != (long *)0x0) && (plVar8 = (long *)*plVar8, plVar8 != (long *)0x0)) {
      do {
        uVar9 = plVar8[1];
        if (uVar9 == uVar6) {
          if ((Node *)plVar8[2] == param_1) {
            plVar1 = (long *)((long *)plVar8[3])[1];
            for (plVar8 = (long *)(*(long **)plVar8[3]); plVar8 != plVar1; plVar8 = plVar8 + 1) {
              *(undefined1 *)(*plVar8 + 0x70) = 0;
            }
            break;
          }
        }
        else {
          if (uVar5 < 2) {
            uVar9 = uVar9 & uVar4 - 1;
          }
          else if (uVar4 <= uVar9) {
            uVar3 = 0;
            if (uVar4 != 0) {
              uVar3 = uVar9 / uVar4;
            }
            uVar9 = uVar9 - uVar3 * uVar4;
          }
          if (uVar9 != uVar7) break;
        }
        plVar8 = (long *)*plVar8;
      } while (plVar8 != (long *)0x0);
    }
  }
  plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0xe0));
  for (plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0xd8)); plVar8 != plVar1; plVar8 = plVar8 + 1) {
    if (*(Node **)(*plVar8 + 0x68) == param_1) {
      *(undefined1 *)(*plVar8 + 0x70) = 0;
    }
  }
  cocos2d_EventDispatcher_setDirtyForNode(self,param_1);
  if (param_2) {
    plVar8 = (long *)lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x230), param_1);
    puVar2 = (undefined8 *)plVar8[1];
    for (puVar10 = (undefined8 *)*plVar8; puVar10 != puVar2; puVar10 = puVar10 + 1) {
      cocos2d_EventDispatcher_resumeEventListenersForTarget(self,(Node *)*puVar10,true);
    }
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_resumeEventListenersForTarget(0x7415c0UL, (void *)static_cast<void (*)(EventDispatcher *, Node *, bool)>(&cocos2d_EventDispatcher_resumeEventListenersForTarget));
