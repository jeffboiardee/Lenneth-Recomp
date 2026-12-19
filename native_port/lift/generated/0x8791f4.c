#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getGLProgramState @ 0x8791f4

/* cocos2d_GLProgramStateCache_getGLProgramState(cocos2d::GLProgram*) */

GLProgramState * __thiscall
cocos2d_GLProgramStateCache_getGLProgramState(GLProgramStateCache *self,GLProgram *param_1)

{
  ulong uVar1;
  long lVar2;
  GLProgramState *this_00;
  ulong uVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  long *plVar7;
  ulong uVar8;
  undefined2 uVar9;
  undefined8 uVar10;
  GLProgram *local_50;
    alignas(8) unsigned char frame_48[0x20];
  
  lVar2 = tpidr_el0;
  (*((long *)((char *)frame_48 + 0x10))) = *(long *)(lVar2 + 0x28);
  uVar3 = *(ulong *)(((unsigned char *)self) + 8);
  local_50 = (GLProgram *)(param_1);
  if (uVar3 != 0) {
    uVar4 = ((ulong)(uint)((int)param_1 << 3) + 8 ^ (ulong)param_1 >> 0x20) * -0x622015f714c7d297;
    uVar10 = (decltype(uVar10))CONCAT17(POPCOUNT((char)(uVar3 >> 0x38)),
                      CONCAT16(POPCOUNT((char)(uVar3 >> 0x30)),
                               CONCAT15(POPCOUNT((char)(uVar3 >> 0x28)),
                                        CONCAT14(POPCOUNT((char)(uVar3 >> 0x20)),
                                                 CONCAT13(POPCOUNT((char)(uVar3 >> 0x18)),
                                                          CONCAT12(POPCOUNT((char)(uVar3 >> 0x10)),
                                                                   CONCAT11(POPCOUNT((char)(uVar3 >>
                                                                                           8)),
                                                                            POPCOUNT((char)uVar3))))
                                                ))));
    uVar9 = (decltype(uVar9))NEON_uaddlv(uVar10,1);
    uVar5 = (uVar4 ^ (ulong)param_1 >> 0x20 ^ uVar4 >> 0x2f) * -0x622015f714c7d297;
    uVar4 = (decltype(uVar4))CONCAT62((int6)((ulong)uVar10 >> 0x10),uVar9) & 0xffffffff;
    uVar5 = (uVar5 ^ uVar5 >> 0x2f) * -0x622015f714c7d297;
    if (uVar4 < 2) {
      uVar6 = uVar3 - 1 & uVar5;
    }
    else {
      uVar6 = uVar5;
      if (uVar3 <= uVar5) {
        uVar6 = 0;
        if (uVar3 != 0) {
          uVar6 = uVar5 / uVar3;
        }
        uVar6 = uVar5 - uVar6 * uVar3;
      }
    }
    plVar7 = (long *)(*(long **)(*(long *)((unsigned char *)self) + uVar6 * 8));
    if ((plVar7 != (long *)0x0) && (plVar7 = (long *)*plVar7, plVar7 != (long *)0x0)) {
      do {
        uVar8 = plVar7[1];
        if (uVar8 == uVar5) {
          if ((GLProgram *)plVar7[2] == param_1) {
            this_00 = (GLProgramState *)plVar7[3];
            goto LAB_00879360;
          }
        }
        else {
          if (uVar4 < 2) {
            uVar8 = uVar8 & uVar3 - 1;
          }
          else if (uVar3 <= uVar8) {
            uVar1 = 0;
            if (uVar3 != 0) {
              uVar1 = uVar8 / uVar3;
            }
            uVar8 = uVar8 - uVar1 * uVar3;
          }
          if (uVar8 != uVar6) break;
        }
        plVar7 = (long *)*plVar7;
      } while (plVar7 != (long *)0x0);
    }
  }
  this_00 = (GLProgramState *)(lift_new(0xf8));
  if (this_00 != (GLProgramState *)0x0) {
                    /* try { // try from 00879314 to 0087931b has its CatchHandler @ 00879394 */
    cocos2d_GLProgramState_GLProgramState(this_00);
    uVar3 = (decltype(uVar3))cocos2d_GLProgramState_init(this_00,param_1);
    if ((uVar3 & 1) != 0) {
      cocos2d_Ref_retain((Ref *)this_00);
      Map<cocos2d::GLProgram*,cocos2d::GLProgramState*>::erase
                ((Map<cocos2d::GLProgram*,cocos2d::GLProgramState*> *)self,&local_50);
      (*((GLProgram **)((char *)frame_48 + 0x0))) = local_50;
      (*((GLProgramState **)((char *)frame_48 + 0x8))) = this_00;
      std::
      __hash_table<std::__hash_value_type<cocos2d::GLProgram*,cocos2d::GLProgramState*>,std::__unordered_map_hasher<cocos2d::GLProgram*,std::__hash_value_type<cocos2d::GLProgram*,cocos2d::GLProgramState*>,std::hash<cocos2d::GLProgram*>,true>,std::__unordered_map_equal<cocos2d::GLProgram*,std::__hash_value_type<cocos2d::GLProgram*,cocos2d::GLProgramState*>,std::equal_to<cocos2d::GLProgram*>,true>,std::allocator<std::__hash_value_type<cocos2d::GLProgram*,cocos2d::GLProgramState*>>>
      ::
      __emplace_unique_key_args<cocos2d::GLProgram*,std::pair<cocos2d::GLProgram*,cocos2d::GLProgramState*>>
                ((void
                  *)self,((GLProgram **)((char *)frame_48 + 0x0)),(pair_conflict *)((GLProgram **)((char *)frame_48 + 0x0)));
    }
    cocos2d_Ref_release((Ref *)this_00);
  }
LAB_00879360:
  if (*(long *)(lVar2 + 0x28) != (*((long *)((char *)frame_48 + 0x10)))) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return this_00;
}


static lift_fn_register lift_reg_cocos2d_GLProgramStateCache_getGLProgramState(0x7791f4UL, (void *)static_cast<GLProgramState * (*)(GLProgramStateCache *, GLProgram *)>(&cocos2d_GLProgramStateCache_getGLProgramState));
