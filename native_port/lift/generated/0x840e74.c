#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003df284(...);
extern "C" void FUN_00844e90(float *param_1,float *param_2) LIFT_C_LABEL("FUN_00844e90");
// visitTarget @ 0x840e74

/* cocos2d_EventDispatcher_visitTarget(cocos2d::Node*, bool) */

void __thiscall
cocos2d_EventDispatcher_visitTarget(EventDispatcher *self,Node *param_1,bool param_2)

{
  undefined8 *puVar1;
  piecewise_construct_t *ppVar2;
  piecewise_construct_t *ppVar3;
  ulong uVar4;
  long lVar5;
  piecewise_construct_t *ppVar6;
  int iVar7;
  long *plVar8;
  void *pvVar9;
  ulong uVar10;
  long lVar11;
  ulong uVar12;
  long lVar13;
  ulong uVar14;
  long *plVar15;
  ulong uVar16;
  ulong uVar17;
  piecewise_construct_t *ppVar18;
  void *pvVar19;
  Node *pNVar20;
  ulong uVar21;
  undefined2 uVar22;
  undefined4 uVar23;
  undefined8 uVar24;
  piecewise_construct_t *local_a0;
  piecewise_construct_t *ppStack_98;
  piecewise_construct_t *local_90;
  Node *local_80;
  piecewise_construct_t *local_78 [2];
  long local_68;
  
  lVar5 = tpidr_el0;
  local_68 = *(long *)(lVar5 + 0x28);
  local_80 = (Node *)(param_1);
  lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x2a0), param_1);
  plVar8 = (long *)lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x230), param_1);
  uVar21 = (ulong)param_1 >> 0x20;
  lVar11 = plVar8[1] - *plVar8;
  if (lVar11 < 1) {
    uVar17 = *(ulong *)(((unsigned char *)self) + 0x68);
    if (uVar17 != 0) {
      uVar10 = ((ulong)(uint)((int)param_1 << 3) + 8 ^ uVar21) * -0x622015f714c7d297;
      uVar24 = (decltype(uVar24))CONCAT17(POPCOUNT((char)(uVar17 >> 0x38)),
                        CONCAT16(POPCOUNT((char)(uVar17 >> 0x30)),
                                 CONCAT15(POPCOUNT((char)(uVar17 >> 0x28)),
                                          CONCAT14(POPCOUNT((char)(uVar17 >> 0x20)),
                                                   CONCAT13(POPCOUNT((char)(uVar17 >> 0x18)),
                                                            CONCAT12(POPCOUNT((char)(uVar17 >> 0x10)
                                                                             ),
                                                                     CONCAT11(POPCOUNT((char)(uVar17
                                                                                             >> 8)),
                                                                              POPCOUNT((char)uVar17)
                                                                             )))))));
      uVar22 = (decltype(uVar22))NEON_uaddlv(uVar24,1);
      uVar10 = (uVar10 ^ uVar21 ^ uVar10 >> 0x2f) * -0x622015f714c7d297;
      uVar21 = (decltype(uVar21))CONCAT62((int6)((ulong)uVar24 >> 0x10),uVar22) & 0xffffffff;
      uVar10 = (uVar10 ^ uVar10 >> 0x2f) * -0x622015f714c7d297;
      if (uVar21 < 2) {
        uVar12 = uVar10 & uVar17 - 1;
      }
      else {
        uVar12 = uVar10;
        if (uVar17 <= uVar10) {
          uVar12 = 0;
          if (uVar17 != 0) {
            uVar12 = uVar10 / uVar17;
          }
          uVar12 = uVar10 - uVar12 * uVar17;
        }
      }
      plVar8 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x60) + uVar12 * 8));
      if ((plVar8 != (long *)0x0) && (plVar8 = (long *)*plVar8, plVar8 != (long *)0x0)) {
        do {
          uVar14 = plVar8[1];
          if (uVar14 == uVar10) {
            if ((Node *)plVar8[2] == param_1) {
              uVar23 = lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x48), param_1);
              local_a0 = (piecewise_construct_t *)local_78;
              ((unsigned char *)local_78)[0] = (piecewise_construct_t *)CONCAT44(((unsigned char *)local_78)[0]._4_4_,uVar23);
              lVar11 = std::
                       __hash_table<std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>,std::__unordered_map_hasher<float,std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>,std::hash<float>,true>,std::__unordered_map_equal<float,std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>,std::equal_to<float>,true>,std::allocator<std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>>>
                       ::
                       __emplace_unique_key_args<float,std::piecewise_construct_t_const&,std::tuple<float&&>,std::tuple<>>
                                 ((float *)(((unsigned char *)self) + 0xb0),(piecewise_construct_t *)local_78,
                                  (void *)&DAT_00a443ab,(void *)&local_a0);
              puVar1 = (undefined8 *)(*(undefined8 **)(lVar11 + 0x20));
              if (puVar1 == *(undefined8 **)(lVar11 + 0x28)) {
                lift_vector_push_back<cocos2d::Node*>((void *)
                           (lVar11 + 0x18),&local_80);
              }
              else {
                *puVar1 = (undefined8)(local_80);
                *(undefined8 **)(lVar11 + 0x20) = puVar1 + 1;
              }
              break;
            }
          }
          else {
            if (uVar21 < 2) {
              uVar14 = uVar14 & uVar17 - 1;
            }
            else if (uVar17 <= uVar14) {
              uVar16 = 0;
              if (uVar17 != 0) {
                uVar16 = uVar14 / uVar17;
              }
              uVar14 = uVar14 - uVar16 * uVar17;
            }
            if (uVar14 != uVar12) break;
          }
          plVar8 = (long *)*plVar8;
        } while (plVar8 != (long *)0x0);
      }
    }
  }
  else {
    pNVar20 = (Node *)(*(Node **)*plVar8);
    lVar11 = lVar11 >> 3;
    if (pNVar20 == (Node *)0x0) {
      uVar17 = 0;
    }
    else {
      uVar10 = 0;
      do {
        iVar7 = lift_icall((void *)(*(long *)((unsigned char *)pNVar20) + 0x30), pNVar20);
        if (-1 < iVar7) {
          uVar17 = uVar10 & 0xffffffff;
          uVar10 = *(ulong *)(((unsigned char *)self) + 0x68);
          goto joined_r0x008410a4;
        }
        cocos2d_EventDispatcher_visitTarget(self,pNVar20,false);
        uVar17 = uVar10 + 1;
        if (lVar11 <= (long)uVar17) {
          uVar17 = (ulong)((int)uVar10 + 1);
          uVar10 = *(ulong *)(((unsigned char *)self) + 0x68);
          goto joined_r0x008410a4;
        }
        pNVar20 = (Node *)(*(Node **)(*plVar8 + uVar10 * 8 + 8));
        uVar10 = uVar17;
      } while (pNVar20 != (Node *)0x0);
    }
    uVar10 = *(ulong *)(((unsigned char *)self) + 0x68);
joined_r0x008410a4:
    if (uVar10 != 0) {
      uVar12 = ((ulong)(uint)((int)param_1 << 3) + 8 ^ uVar21) * -0x622015f714c7d297;
      uVar24 = (decltype(uVar24))CONCAT17(POPCOUNT((char)(uVar10 >> 0x38)),
                        CONCAT16(POPCOUNT((char)(uVar10 >> 0x30)),
                                 CONCAT15(POPCOUNT((char)(uVar10 >> 0x28)),
                                          CONCAT14(POPCOUNT((char)(uVar10 >> 0x20)),
                                                   CONCAT13(POPCOUNT((char)(uVar10 >> 0x18)),
                                                            CONCAT12(POPCOUNT((char)(uVar10 >> 0x10)
                                                                             ),
                                                                     CONCAT11(POPCOUNT((char)(uVar10
                                                                                             >> 8)),
                                                                              POPCOUNT((char)uVar10)
                                                                             )))))));
      uVar22 = (decltype(uVar22))NEON_uaddlv(uVar24,1);
      uVar12 = (uVar12 ^ uVar21 ^ uVar12 >> 0x2f) * -0x622015f714c7d297;
      uVar21 = (decltype(uVar21))CONCAT62((int6)((ulong)uVar24 >> 0x10),uVar22) & 0xffffffff;
      uVar12 = (uVar12 ^ uVar12 >> 0x2f) * -0x622015f714c7d297;
      if (uVar21 < 2) {
        uVar14 = uVar12 & uVar10 - 1;
      }
      else {
        uVar14 = uVar12;
        if (uVar10 <= uVar12) {
          uVar14 = 0;
          if (uVar10 != 0) {
            uVar14 = uVar12 / uVar10;
          }
          uVar14 = uVar12 - uVar14 * uVar10;
        }
      }
      plVar15 = (long *)(*(long **)(*(long *)(((unsigned char *)self) + 0x60) + uVar14 * 8));
      if ((plVar15 != (long *)0x0) && (plVar15 = (long *)*plVar15, plVar15 != (long *)0x0)) {
        do {
          uVar16 = plVar15[1];
          if (uVar16 == uVar12) {
            if ((Node *)plVar15[2] == param_1) {
              uVar23 = lift_icall((void *)(*(long *)((unsigned char *)param_1) + 0x48), param_1);
              local_a0 = (piecewise_construct_t *)local_78;
              ((unsigned char *)local_78)[0] = (piecewise_construct_t *)CONCAT44(((unsigned char *)local_78)[0]._4_4_,uVar23);
              lVar13 = std::
                       __hash_table<std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>,std::__unordered_map_hasher<float,std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>,std::hash<float>,true>,std::__unordered_map_equal<float,std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>,std::equal_to<float>,true>,std::allocator<std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>>>
                       ::
                       __emplace_unique_key_args<float,std::piecewise_construct_t_const&,std::tuple<float&&>,std::tuple<>>
                                 ((float *)(((unsigned char *)self) + 0xb0),(piecewise_construct_t *)local_78,
                                  (void *)&DAT_00a443ab,(void *)&local_a0);
              puVar1 = (undefined8 *)(*(undefined8 **)(lVar13 + 0x20));
              if (puVar1 == *(undefined8 **)(lVar13 + 0x28)) {
                lift_vector_push_back<cocos2d::Node*>((void *)
                           (lVar13 + 0x18),&local_80);
              }
              else {
                *puVar1 = (undefined8)(local_80);
                *(undefined8 **)(lVar13 + 0x20) = puVar1 + 1;
              }
              break;
            }
          }
          else {
            if (uVar21 < 2) {
              uVar16 = uVar16 & uVar10 - 1;
            }
            else if (uVar10 <= uVar16) {
              uVar4 = 0;
              if (uVar10 != 0) {
                uVar4 = uVar16 / uVar10;
              }
              uVar16 = uVar16 - uVar4 * uVar10;
            }
            if (uVar16 != uVar14) break;
          }
          plVar15 = (long *)*plVar15;
        } while (plVar15 != (long *)0x0);
      }
    }
    for (uVar17 = uVar17 & 0xffffffff; (long)uVar17 < lVar11; uVar17 = uVar17 + 1) {
      pNVar20 = (Node *)(*(Node **)(*plVar8 + uVar17 * 8));
      if (pNVar20 != (Node *)0x0) {
        cocos2d_EventDispatcher_visitTarget(self,pNVar20,false);
      }
    }
  }
  if (param_2) {
    ppStack_98 = (piecewise_construct_t *)0x0;
    local_90 = (piecewise_construct_t *)0x0;
    local_a0 = (piecewise_construct_t *)0x0;
    uVar21 = *(ulong *)(((unsigned char *)self) + 200);
    if (uVar21 == 0) {
      plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0xc0));
      local_a0 = (piecewise_construct_t *)(ppStack_98);
    }
    else {
      if (uVar21 >> 0x3e != 0) {
                    /* try { // try from 008413f4 to 008413ff has its CatchHandler @ 00841400 */
                    /* WARNING: Subroutine does not return */
        FUN_003df284("allocator<T>::allocate(size_t n) \'n\' exceeds maximum supported size");
      }
                    /* try { // try from 00841200 to 00841203 has its CatchHandler @ 00841400 */
      local_a0 = (piecewise_construct_t *)(lift_new(uVar21 << 2));
      local_90 = (piecewise_construct_t *)(((unsigned char *)local_a0) + uVar21 * 4);
      plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0xc0));
    }
    ppStack_98 = (piecewise_construct_t *)(local_a0);
    if (plVar8 != (long *)0x0) {
      do {
        if (ppStack_98 == local_90) {
                    /* try { // try from 00841244 to 0084124b has its CatchHandler @ 00841404 */
          lift_vector_push_back<float>((void *)&local_a0,(float *)(plVar8 + 2))
          ;
          plVar8 = (long *)*plVar8;
        }
        else {
          *(float *)ppStack_98 = *(float *)(plVar8 + 2);
          plVar8 = (long *)*plVar8;
          ppStack_98 = (piecewise_construct_t *)(((unsigned char *)ppStack_98) + 4);
        }
      } while (plVar8 != (long *)0x0);
    }
    FUN_00844e90((float *)(local_a0), (float *)(ppStack_98));
    ppVar6 = (piecewise_construct_t *)(ppStack_98);
    if (local_a0 != ppStack_98) {
      ppVar18 = (piecewise_construct_t *)(local_a0);
      do {
                    /* try { // try from 008412d8 to 008412ef has its CatchHandler @ 00841408 */
        ((unsigned char *)local_78)[0] = ppVar18;
        lVar11 = std::
                 __hash_table<std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>,std::__unordered_map_hasher<float,std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>,std::hash<float>,true>,std::__unordered_map_equal<float,std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>,std::equal_to<float>,true>,std::allocator<std::__hash_value_type<float,std::vector<cocos2d::Node*,std::allocator<cocos2d::Node*>>>>>
                 ::
                 __emplace_unique_key_args<float,std::piecewise_construct_t_const&,std::tuple<float_const&>,std::tuple<>>
                           ((float *)(((unsigned char *)self) + 0xb0),ppVar18,(void *)&DAT_00a443ab,(void *)local_78)
        ;
        ppVar3 = (piecewise_construct_t *)(*(piecewise_construct_t **)(lVar11 + 0x20));
        for (ppVar2 = (piecewise_construct_t *)(*(piecewise_construct_t **)(lVar11 + 0x18)); ppVar2 != ppVar3;
            ppVar2 = ((unsigned char *)ppVar2) + 8) {
          iVar7 = *(int *)(((unsigned char *)self) + 0x128);
          *(int *)(((unsigned char *)self) + 0x128) = iVar7 + 1;
                    /* try { // try from 0084130c to 00841323 has its CatchHandler @ 0084140c */
          ((unsigned char *)local_78)[0] = ppVar2;
          lVar11 = std::
                   __hash_table<std::__hash_value_type<cocos2d::Node*,int>,std::__unordered_map_hasher<cocos2d::Node*,std::__hash_value_type<cocos2d::Node*,int>,std::hash<cocos2d::Node*>,true>,std::__unordered_map_equal<cocos2d::Node*,std::__hash_value_type<cocos2d::Node*,int>,std::equal_to<cocos2d::Node*>,true>,std::allocator<std::__hash_value_type<cocos2d::Node*,int>>>
                   ::
                   __emplace_unique_key_args<cocos2d::Node*,std::piecewise_construct_t_const&,std::tuple<cocos2d::Node*const&>,std::tuple<>>
                             ((Node **)(((unsigned char *)self) + 0x88),ppVar2,(void *)&DAT_00a443ab,(void *)local_78
                             );
          *(int *)(lVar11 + 0x18) = iVar7 + 1;
        }
        ppVar18 = (piecewise_construct_t *)(((unsigned char *)ppVar18) + 4);
      } while (ppVar18 != ppVar6);
    }
    if (*(long *)(((unsigned char *)self) + 200) != 0) {
      puVar1 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0xc0));
      while (puVar1 != (void *)0x0) {
        pvVar9 = (void *)puVar1[3];
        pvVar19 = (void *)*puVar1;
        if (pvVar9 != (void *)0x0) {
          puVar1[4] = (undefined8)(pvVar9);
          lift_delete(pvVar9);
        }
        lift_delete(puVar1);
        puVar1 = (undefined8 *)(pvVar19);
      }
      lVar11 = *(long *)(((unsigned char *)self) + 0xb8);
      *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
      if (lVar11 != 0) {
        lVar13 = 0;
        do {
          *(undefined8 *)(*(long *)(((unsigned char *)self) + 0xb0) + lVar13 * 8) = 0;
          lVar13 = lVar13 + 1;
        } while (lVar11 != lVar13);
      }
      *(undefined8 *)(((unsigned char *)self) + 200) = 0;
    }
    if (local_a0 != (piecewise_construct_t *)0x0) {
      ppStack_98 = (piecewise_construct_t *)(local_a0);
      lift_delete(local_a0);
    }
  }
  if (*(long *)(lVar5 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_EventDispatcher_visitTarget(0x740e74UL, (void *)static_cast<void (*)(EventDispatcher *, Node *, bool)>(&cocos2d_EventDispatcher_visitTarget));
