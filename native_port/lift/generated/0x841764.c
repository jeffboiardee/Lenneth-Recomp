#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setDirtyForNode @ 0x841764

/* cocos2d_EventDispatcher_setDirtyForNode(cocos2d::Node*) */

void __thiscall cocos2d_EventDispatcher_setDirtyForNode__0x841764(EventDispatcher *self,Node *param_1)

{
  undefined8 *puVar1;
  ulong uVar2;
  void *p_Var3;
  ulong uVar4;
  Node *pNVar5;
  long lVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  long *plVar10;
  ulong uVar11;
  undefined8 *puVar12;
  EventDispatcher *pEVar13;
  EventDispatcher *pEVar14;
  undefined2 uVar15;
  undefined8 uVar16;
  
  uVar4 = *(ulong *)(((unsigned char *)self) + 0x68);
  if (uVar4 != 0) {
    uVar7 = ((ulong)(uint)((int)param_1 << 3) + 8 ^ (ulong)param_1 >> 0x20) * -0x622015f714c7d297;
    uVar16 = (decltype(uVar16))CONCAT17(POPCOUNT((char)(uVar4 >> 0x38)),
                      CONCAT16(POPCOUNT((char)(uVar4 >> 0x30)),
                               CONCAT15(POPCOUNT((char)(uVar4 >> 0x28)),
                                        CONCAT14(POPCOUNT((char)(uVar4 >> 0x20)),
                                                 CONCAT13(POPCOUNT((char)(uVar4 >> 0x18)),
                                                          CONCAT12(POPCOUNT((char)(uVar4 >> 0x10)),
                                                                   CONCAT11(POPCOUNT((char)(uVar4 >>
                                                                                           8)),
                                                                            POPCOUNT((char)uVar4))))
                                                ))));
    uVar15 = (decltype(uVar15))NEON_uaddlv(uVar16,1);
    uVar8 = (uVar7 ^ (ulong)param_1 >> 0x20 ^ uVar7 >> 0x2f) * -0x622015f714c7d297;
    uVar7 = (decltype(uVar7))CONCAT62((int6)((ulong)uVar16 >> 0x10),uVar15) & 0xffffffff;
    uVar8 = (uVar8 ^ uVar8 >> 0x2f) * -0x622015f714c7d297;
    if (uVar7 < 2) {
      uVar9 = uVar4 - 1 & uVar8;
    }
    else {
      uVar9 = uVar8;
      if (uVar4 <= uVar8) {
        uVar9 = 0;
        if (uVar4 != 0) {
          uVar9 = uVar8 / uVar4;
        }
        uVar9 = uVar8 - uVar9 * uVar4;
      }
    }
    plVar10 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x60) + uVar9 * 8));
    if ((plVar10 != (long *)0x0) && (plVar10 = (long *)*plVar10, plVar10 != (long *)0x0)) {
      do {
        uVar11 = plVar10[1];
        if (uVar11 == uVar8) {
          if ((Node *)plVar10[2] == param_1) {
            pEVar13 = (EventDispatcher *)(((unsigned char *)self) + 0x110);
            pEVar14 = (EventDispatcher *)(*(EventDispatcher **)(((unsigned char *)self) + 0x110));
            if (*(EventDispatcher **)(((unsigned char *)self) + 0x110) != (EventDispatcher *)0x0) goto LAB_00841868;
            lVar6 = *(long *)pEVar13;
            pEVar14 = (EventDispatcher *)(pEVar13);
            goto joined_r0x008418b8;
          }
        }
        else {
          if (uVar7 < 2) {
            uVar11 = uVar11 & uVar4 - 1;
          }
          else if (uVar4 <= uVar11) {
            uVar2 = 0;
            if (uVar4 != 0) {
              uVar2 = uVar11 / uVar4;
            }
            uVar11 = uVar11 - uVar2 * uVar4;
          }
          if (uVar11 != uVar9) break;
        }
        plVar10 = (long *)*plVar10;
      } while (plVar10 != (long *)0x0);
    }
  }
LAB_00841904:
  plVar10 = (long *)lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x230), param_1);
  puVar1 = (undefined8 *)plVar10[1];
  for (puVar12 = (undefined8 *)*plVar10; puVar12 != puVar1; puVar12 = puVar12 + 1) {
    cocos2d_EventDispatcher_setDirtyForNode(self,(Node *)*puVar12);
  }
  return;
LAB_00841868:
  pNVar5 = (Node *)(*(Node **)(((unsigned char *)pEVar14) + 0x20));
  if (!(param_1 > pNVar5 || pNVar5 == param_1)) {
    pEVar13 = (EventDispatcher *)(pEVar14);
    if (*(EventDispatcher **)pEVar14 == (EventDispatcher *)0x0) goto LAB_008418b4;
    pEVar14 = (EventDispatcher *)(*(EventDispatcher **)pEVar14);
    goto LAB_00841868;
  }
  if (param_1 <= pNVar5) goto LAB_008418b4;
  pEVar13 = (EventDispatcher *)(((unsigned char *)pEVar14) + 8);
  if (*(EventDispatcher **)pEVar13 == (EventDispatcher *)0x0) goto LAB_008418b4;
  pEVar14 = (EventDispatcher *)(*(EventDispatcher **)pEVar13);
  goto LAB_00841868;
LAB_008418b4:
  lVar6 = *(long *)pEVar13;
joined_r0x008418b8:
  if (lVar6 == 0) {
    p_Var3 = (void *)(lift_new(0x28));
    *(Node **)((char *)p_Var3 + 0x20) = param_1;
    *(undefined8 *)p_Var3 = 0;
    *(undefined8 *)((char *)p_Var3 + 8) = 0;
    *(EventDispatcher **)((char *)p_Var3 + 0x10) = pEVar14;
    *(void **)pEVar13 = p_Var3;
    if (**(long **)(((unsigned char *)self) + 0x108) != 0) {
      *(long *)(((unsigned char *)self) + 0x108) = **(long **)(((unsigned char *)self) + 0x108);
      p_Var3 = (void *)(*(void **)pEVar13);
    }
    std::__tree_balance_after_insert<std::__tree_node_base<void*>*>
              (*(void **)(((unsigned char *)self) + 0x110),p_Var3);
    *(long *)(((unsigned char *)self) + 0x118) = *(long *)(((unsigned char *)self) + 0x118) + 1;
  }
  goto LAB_00841904;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_setDirtyForNode(0x741764UL, (void *)static_cast<void (*)(EventDispatcher *, Node *)>(&cocos2d_EventDispatcher_setDirtyForNode__0x841764));
