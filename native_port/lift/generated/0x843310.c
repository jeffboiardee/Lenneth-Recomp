#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateDirtyFlagForSceneGraph @ 0x843310

/* cocos2d_EventDispatcher_updateDirtyFlagForSceneGraph() */

void __thiscall cocos2d_EventDispatcher_updateDirtyFlagForSceneGraph(EventDispatcher *self)

{
  EventDispatcher *pEVar1;
  long *plVar2;
  ulong uVar3;
  EventDispatcher *pEVar4;
  ulong uVar5;
  EventDispatcher *pEVar6;
  ulong uVar7;
  EventDispatcher *pEVar8;
  long lVar9;
  ulong uVar10;
  ulong uVar11;
  ulong uVar12;
  long *plVar13;
  ulong uVar14;
  undefined2 uVar15;
  undefined8 uVar16;
  
  if (*(long *)(((unsigned char *)self) + 0x118) != 0) {
    pEVar1 = (EventDispatcher *)(((unsigned char *)self) + 0x110);
    if (*(EventDispatcher **)(((unsigned char *)self) + 0x108) != pEVar1) {
      uVar5 = *(ulong *)(((unsigned char *)self) + 0x68);
      pEVar4 = (EventDispatcher *)(*(EventDispatcher **)(((unsigned char *)self) + 0x108));
      do {
        if (uVar5 != 0) {
          uVar7 = *(ulong *)(((unsigned char *)pEVar4) + 0x20);
          uVar16 = (decltype(uVar16))CONCAT17(POPCOUNT((char)(uVar5 >> 0x38)),
                            CONCAT16(POPCOUNT((char)(uVar5 >> 0x30)),
                                     CONCAT15(POPCOUNT((char)(uVar5 >> 0x28)),
                                              CONCAT14(POPCOUNT((char)(uVar5 >> 0x20)),
                                                       CONCAT13(POPCOUNT((char)(uVar5 >> 0x18)),
                                                                CONCAT12(POPCOUNT((char)(uVar5 >> 
                                                  0x10)),CONCAT11(POPCOUNT((char)(uVar5 >> 8)),
                                                                  POPCOUNT((char)uVar5))))))));
          uVar15 = (decltype(uVar15))NEON_uaddlv(uVar16,1);
          uVar10 = ((ulong)(uint)((int)uVar7 << 3) + 8 ^ uVar7 >> 0x20) * -0x622015f714c7d297;
          uVar11 = (uVar10 ^ uVar7 >> 0x20 ^ uVar10 >> 0x2f) * -0x622015f714c7d297;
          uVar10 = (decltype(uVar10))CONCAT62((int6)((ulong)uVar16 >> 0x10),uVar15) & 0xffffffff;
          uVar11 = (uVar11 ^ uVar11 >> 0x2f) * -0x622015f714c7d297;
          if (uVar10 < 2) {
            uVar12 = uVar11 & uVar5 - 1;
          }
          else {
            uVar12 = uVar11;
            if (uVar5 <= uVar11) {
              uVar12 = 0;
              if (uVar5 != 0) {
                uVar12 = uVar11 / uVar5;
              }
              uVar12 = uVar11 - uVar12 * uVar5;
            }
          }
          plVar13 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x60) + uVar12 * 8));
          if ((plVar13 != (long *)0x0) && (plVar13 = (long *)*plVar13, plVar13 != (long *)0x0)) {
LAB_0084340c:
            uVar14 = plVar13[1];
            if (uVar14 == uVar11) {
              if (plVar13[2] != uVar7) goto LAB_00843404;
              plVar2 = (long *)((long *)plVar13[3])[1];
              for (plVar13 = (long *)(*(long **)plVar13[3]); plVar13 != plVar2; plVar13 = plVar13 + 1) {
                cocos2d_EventDispatcher_setDirty(self,*plVar13 + 0x48,2);
              }
            }
            else {
              if (uVar10 < 2) {
                uVar14 = uVar14 & uVar5 - 1;
              }
              else if (uVar5 <= uVar14) {
                uVar3 = 0;
                if (uVar5 != 0) {
                  uVar3 = uVar14 / uVar5;
                }
                uVar14 = uVar14 - uVar3 * uVar5;
              }
              if (uVar14 == uVar12) goto LAB_00843404;
            }
          }
        }
LAB_00843470:
        pEVar6 = (EventDispatcher *)(*(EventDispatcher **)(((unsigned char *)pEVar4) + 8));
        if (*(EventDispatcher **)(((unsigned char *)pEVar4) + 8) == (EventDispatcher *)0x0) {
          pEVar6 = (EventDispatcher *)(((unsigned char *)pEVar4) + 0x10);
          pEVar8 = (EventDispatcher *)(*(EventDispatcher **)pEVar6);
          if (*(EventDispatcher **)pEVar8 != pEVar4) {
            do {
              lVar9 = *(long *)pEVar6;
              pEVar6 = (EventDispatcher *)(lVar9 + 0x10);
              pEVar8 = (EventDispatcher *)(*(EventDispatcher **)pEVar6);
            } while (*(long *)pEVar8 != lVar9);
          }
        }
        else {
          do {
            pEVar8 = (EventDispatcher *)(pEVar6);
            pEVar6 = (EventDispatcher *)(*(EventDispatcher **)pEVar8);
          } while (*(EventDispatcher **)pEVar8 != (EventDispatcher *)0x0);
        }
        if (pEVar8 == pEVar1) break;
        uVar5 = *(ulong *)(((unsigned char *)self) + 0x68);
        pEVar4 = (EventDispatcher *)(pEVar8);
      } while( true );
    }
    std::
    __tree<cocos2d::Node*,std::less<cocos2d::Node*>,std::allocator<cocos2d::Node*>>
    ::destroy((void
               *)(((unsigned char *)self) + 0x108),*(__tree_node **)(((unsigned char *)self) + 0x110));
    *(undefined8 *)(((unsigned char *)self) + 0x110) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x118) = 0;
    *(EventDispatcher **)(((unsigned char *)self) + 0x108) = pEVar1;
  }
  return;
LAB_00843404:
  plVar13 = (long *)*plVar13;
  if (plVar13 == (long *)0x0) goto LAB_00843470;
  goto LAB_0084340c;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_updateDirtyFlagForSceneGraph(0x743310UL, (void *)static_cast<void (*)(EventDispatcher *)>(&cocos2d_EventDispatcher_updateDirtyFlagForSceneGraph));
