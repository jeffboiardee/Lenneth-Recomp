#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// associateNodeAndEventListener @ 0x842084

/* cocos2d_EventDispatcher_associateNodeAndEventListener(cocos2d::Node*, cocos2d::EventListener*)
    */

void __thiscall
cocos2d_EventDispatcher_associateNodeAndEventListener__0x842084(EventDispatcher *self,Node *param_1,EventListener *param_2)

{
  undefined8 *puVar1;
  ulong uVar2;
  long lVar3;
  void *this_00;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  long *plVar8;
  ulong uVar9;
  undefined2 uVar10;
  undefined8 uVar11;
    alignas(8) unsigned char frame_50[0x20];
  void *pvStack_48;
  
  lVar3 = tpidr_el0;
  (*((long *)((char *)frame_50 + 0x18))) = *(long *)(lVar3 + 0x28);
  uVar4 = *(ulong *)(((unsigned char *)self) + 0x68);
  (*((EventListener **)((char *)frame_50 + 0x10))) = param_2;
  if (uVar4 != 0) {
    uVar5 = ((ulong)(uint)((int)param_1 << 3) + 8 ^ (ulong)param_1 >> 0x20) * -0x622015f714c7d297;
    uVar11 = (decltype(uVar11))CONCAT17(POPCOUNT((char)(uVar4 >> 0x38)),
                      CONCAT16(POPCOUNT((char)(uVar4 >> 0x30)),
                               CONCAT15(POPCOUNT((char)(uVar4 >> 0x28)),
                                        CONCAT14(POPCOUNT((char)(uVar4 >> 0x20)),
                                                 CONCAT13(POPCOUNT((char)(uVar4 >> 0x18)),
                                                          CONCAT12(POPCOUNT((char)(uVar4 >> 0x10)),
                                                                   CONCAT11(POPCOUNT((char)(uVar4 >>
                                                                                           8)),
                                                                            POPCOUNT((char)uVar4))))
                                                ))));
    uVar10 = (decltype(uVar10))NEON_uaddlv(uVar11,1);
    uVar6 = (uVar5 ^ (ulong)param_1 >> 0x20 ^ uVar5 >> 0x2f) * -0x622015f714c7d297;
    uVar5 = (decltype(uVar5))CONCAT62((int6)((ulong)uVar11 >> 0x10),uVar10) & 0xffffffff;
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
            this_00 = (void
                       *)plVar8[3];
            goto LAB_008421c0;
          }
        }
        else {
          if (uVar5 < 2) {
            uVar9 = uVar9 & uVar4 - 1;
          }
          else if (uVar4 <= uVar9) {
            uVar2 = 0;
            if (uVar4 != 0) {
              uVar2 = uVar9 / uVar4;
            }
            uVar9 = uVar9 - uVar2 * uVar4;
          }
          if (uVar9 != uVar7) break;
        }
        plVar8 = (long *)*plVar8;
      } while (plVar8 != (long *)0x0);
    }
  }
  this_00 = (decltype(this_00))lift_new(0x18);
  if (this_00 !=
      (void *)0x0) {
    *(undefined8 *)this_00 = 0;
    *(undefined8 *)((char *)this_00 + 8) = 0;
    *(undefined8 *)((char *)this_00 + 0x10) = 0;
  }
  (*((Node **)((char *)frame_50 + 0x0))) = param_1;
  pvStack_48 = this_00;
  std::
  __hash_table<std::__hash_value_type<cocos2d::Node*,std::vector<cocos2d::EventListener*,std::allocator<cocos2d::EventListener*>>*>,std::__unordered_map_hasher<cocos2d::Node*,std::__hash_value_type<cocos2d::Node*,std::vector<cocos2d::EventListener*,std::allocator<cocos2d::EventListener*>>*>,std::hash<cocos2d::Node*>,true>,std::__unordered_map_equal<cocos2d::Node*,std::__hash_value_type<cocos2d::Node*,std::vector<cocos2d::EventListener*,std::allocator<cocos2d::EventListener*>>*>,std::equal_to<cocos2d::Node*>,true>,std::allocator<std::__hash_value_type<cocos2d::Node*,std::vector<cocos2d::EventListener*,std::allocator<cocos2d::EventListener*>>*>>>
  ::
  __emplace_unique_key_args<cocos2d::Node*,std::pair<cocos2d::Node*,std::vector<cocos2d::EventListener*,std::allocator<cocos2d::EventListener*>>*>>
            ((void
              *)(((unsigned char *)self) + 0x60),((Node **)((char *)frame_50 + 0x0)),(pair_conflict *)((Node **)((char *)frame_50 + 0x0)));
LAB_008421c0:
  puVar1 = (undefined8 *)(*(undefined8 **)((char *)this_00 + 8));
  if (puVar1 == *(undefined8 **)((char *)this_00 + 0x10)) {
    lift_vector_push_back<cocos2d::EventListener*>(this_00,((EventListener **)((char *)frame_50 + 0x10)));
  }
  else {
    *puVar1 = (undefined8)((*((EventListener **)((char *)frame_50 + 0x10))));
    *(undefined8 **)((char *)this_00 + 8) = puVar1 + 1;
  }
  if (*(long *)(lVar3 + 0x28) != (*((long *)((char *)frame_50 + 0x18)))) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_associateNodeAndEventListener(0x742084UL, (void *)static_cast<void (*)(EventDispatcher *, Node *, EventListener *)>(&cocos2d_EventDispatcher_associateNodeAndEventListener__0x842084));
