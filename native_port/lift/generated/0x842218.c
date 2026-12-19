#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// dissociateNodeAndEventListener @ 0x842218

/* cocos2d_EventDispatcher_dissociateNodeAndEventListener(cocos2d::Node*, cocos2d::EventListener*)
    */

void __thiscall
cocos2d_EventDispatcher_dissociateNodeAndEventListener(EventDispatcher *self,Node *param_1,EventListener *param_2)

{
  size_t __n;
  ulong uVar1;
  long lVar2;
  void *pvVar3;
  ulong uVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  long *plVar10;
  ulong uVar11;
  long *plVar12;
  undefined8 *puVar13;
  undefined2 uVar14;
  undefined8 uVar15;
  void *local_60 [3];
  long local_48;
  
  lVar2 = tpidr_el0;
  local_48 = *(long *)(lVar2 + 0x28);
  uVar4 = *(ulong *)(((unsigned char *)self) + 0x68);
  if (uVar4 != 0) {
    uVar7 = ((ulong)(uint)((int)param_1 << 3) + 8 ^ (ulong)param_1 >> 0x20) * -0x622015f714c7d297;
    uVar15 = (decltype(uVar15))CONCAT17(POPCOUNT((char)(uVar4 >> 0x38)),
                      CONCAT16(POPCOUNT((char)(uVar4 >> 0x30)),
                               CONCAT15(POPCOUNT((char)(uVar4 >> 0x28)),
                                        CONCAT14(POPCOUNT((char)(uVar4 >> 0x20)),
                                                 CONCAT13(POPCOUNT((char)(uVar4 >> 0x18)),
                                                          CONCAT12(POPCOUNT((char)(uVar4 >> 0x10)),
                                                                   CONCAT11(POPCOUNT((char)(uVar4 >>
                                                                                           8)),
                                                                            POPCOUNT((char)uVar4))))
                                                ))));
    uVar14 = (decltype(uVar14))NEON_uaddlv(uVar15,1);
    uVar8 = (uVar7 ^ (ulong)param_1 >> 0x20 ^ uVar7 >> 0x2f) * -0x622015f714c7d297;
    uVar7 = (decltype(uVar7))CONCAT62((int6)((ulong)uVar15 >> 0x10),uVar14) & 0xffffffff;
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
            plVar12 = (long *)plVar10[3];
            puVar5 = (undefined8 *)*plVar12;
            puVar6 = (undefined8 *)plVar12[1];
            puVar13 = (undefined8 *)(puVar5);
            if ((puVar5 != puVar6) && ((EventListener *)*puVar5 != param_2)) goto LAB_00842340;
            if (puVar5 == puVar6) goto LAB_00842394;
            goto LAB_00842370;
          }
        }
        else {
          if (uVar7 < 2) {
            uVar11 = uVar11 & uVar4 - 1;
          }
          else if (uVar4 <= uVar11) {
            uVar1 = 0;
            if (uVar4 != 0) {
              uVar1 = uVar11 / uVar4;
            }
            uVar11 = uVar11 - uVar1 * uVar4;
          }
          if (uVar11 != uVar9) break;
        }
        plVar10 = (long *)*plVar10;
      } while (plVar10 != (long *)0x0);
    }
  }
  goto LAB_008423d4;
  while ((EventListener *)*puVar13 != param_2) {
LAB_00842340:
    puVar13 = (undefined8 *)(puVar13 + 1);
    if (puVar6 == puVar13) goto LAB_00842394;
  }
  if (puVar13 != puVar6) {
LAB_00842370:
    __n = (long)puVar6 - (long)(puVar13 + 1);
    if (__n != 0) {
      memmove(puVar13,puVar13 + 1,__n);
    }
    puVar5 = (undefined8 *)*plVar12;
    puVar6 = (undefined8 *)(puVar13 + ((long)__n >> 3));
    plVar12[1] = (long)puVar6;
  }
LAB_00842394:
  if (puVar5 == puVar6) {
    std::
    __hash_table<std::__hash_value_type<cocos2d::Node*,std::vector<cocos2d::EventListener*,std::allocator<cocos2d::EventListener*>>*>,std::__unordered_map_hasher<cocos2d::Node*,std::__hash_value_type<cocos2d::Node*,std::vector<cocos2d::EventListener*,std::allocator<cocos2d::EventListener*>>*>,std::hash<cocos2d::Node*>,true>,std::__unordered_map_equal<cocos2d::Node*,std::__hash_value_type<cocos2d::Node*,std::vector<cocos2d::EventListener*,std::allocator<cocos2d::EventListener*>>*>,std::equal_to<cocos2d::Node*>,true>,std::allocator<std::__hash_value_type<cocos2d::Node*,std::vector<cocos2d::EventListener*,std::allocator<cocos2d::EventListener*>>*>>>
    ::remove(local_60,((unsigned char *)self) + 0x60,plVar10);
    pvVar3 = local_60[0];
    local_60[0] = (void *)0x0;
    if (pvVar3 != (void *)0x0) {
      lift_delete(pvVar3);
    }
    pvVar3 = (void *)*plVar12;
    if (pvVar3 != (void *)0x0) {
      plVar12[1] = (long)pvVar3;
      lift_delete(pvVar3);
    }
    lift_delete(plVar12);
  }
LAB_008423d4:
  if (*(long *)(lVar2 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_dissociateNodeAndEventListener(0x742218UL, (void *)static_cast<void (*)(EventDispatcher *, Node *, EventListener *)>(&cocos2d_EventDispatcher_dissociateNodeAndEventListener));
