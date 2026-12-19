#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// allocParts @ 0x406380

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* ss_Player_allocParts(int, bool) */

void __thiscall ss_Player_allocParts(Player *self,int param_1,bool param_2)

{
  long *plVar1;
  void *this_00;
  bool bVar2;
  undefined8 *puVar3;
  size_t __n;
  long lVar4;
  undefined8 uVar5;
  undefined *puVar6;
  Ref *pRVar7;
  GLProgram *pGVar8;
  Ref *this_01;
  long lVar9;
  long *plVar10;
  long *plVar11;
  ulong uVar12;
  undefined8 *puVar13;
  int iVar14;
  long lVar15;
  unsigned char RVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  undefined8 uVar19;
  undefined8 uVar20;
  undefined8 uVar21;
  undefined8 uVar22;
  undefined8 uVar23;
  undefined8 uVar24;
  undefined8 uVar25;
  Ref *local_70;
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  this_00 = (void *)(((unsigned char *)self) + 0x520);
  lVar9 = *(long *)(((unsigned char *)self) + 0x520);
  iVar14 = (int)((ulong)(*(long *)(((unsigned char *)self) + 0x528) - lVar9) >> 3);
  if (iVar14 < param_1) {
    /* NOTE: hand-fixed: getGlobalZOrder() (vtable +0x48) returns a float in s0, and setGlobalZOrder(float) (vtable +0x40)
       takes (sprite, z); Ghidra read the result as an integer and swapped the arguments. */
    float globalZ = lift_icall_r<float>((void *)(*(long *)((unsigned char *)self) + 0x48), self);
    iVar14 = param_1 - iVar14;
    do {
      pRVar7 = (Ref *)CustomSprite_create();
      if ((unsigned char)param_2 != ((unsigned char *)pRVar7)[0x4e0]) {
        if (param_2) {
          pGVar8 = (GLProgram *)CustomSprite_getCustomShaderProgram();
          bVar2 = pGVar8 == (GLProgram *)0x0;
          if (bVar2) {
            pGVar8 = (GLProgram *)(*(GLProgram **)(((unsigned char *)pRVar7) + 0x4d8));
            lVar9 = *(long *)(((unsigned char *)pRVar7) + 0x4f8);
          }
          else {
            lVar9 = *(long *)(((unsigned char *)pRVar7) + 0x4f8);
          }
          RVar16 = (unsigned char)!bVar2;
          if (lVar9 == 0) {
            this_01 = (Ref *)cocos2d_GLProgramState_create(pGVar8);
            *(Ref **)(((unsigned char *)pRVar7) + 0x4f8) = this_01;
            cocos2d_Ref_retain(this_01);
            lVar9 = *(long *)(((unsigned char *)pRVar7) + 0x4f8);
          }
          lift_icall((void *)(*(long *)((unsigned char *)pRVar7) + 0x300), pRVar7,lVar9);
        }
        else {
          lift_icall((void *)(*(long *)((unsigned char *)pRVar7) + 0x2f8), pRVar7,*(long *)(((unsigned char *)pRVar7) + 0x4d8));
          RVar16 = (unsigned char)0x0;
        }
        ((unsigned char *)pRVar7)[0x4e0] = RVar16;
      }
      if (globalZ != 0.0f) {
        lift_icall((void *)(*(long *)((unsigned char *)pRVar7) + 0x40), pRVar7,globalZ);
      }
      plVar10 = (long *)(*(long **)(((unsigned char *)self) + 0x528));
      local_70 = (Ref *)(pRVar7);
      if (plVar10 == *(long **)(((unsigned char *)self) + 0x530)) {
        lift_vector_push_back<cocos2d::Sprite*>(this_00,(Sprite **)&local_70);
      }
      else {
        *plVar10 = (long)pRVar7;
        *(long **)(((unsigned char *)self) + 0x528) = plVar10 + 1;
      }
      cocos2d_Ref_retain(local_70);
      lift_icall((void *)(*(long *)((unsigned char *)self) + 0x1f8), self,pRVar7);
      iVar14 = iVar14 + -1;
    } while (iVar14 != 0);
  }
  else {
    if (param_1 < iVar14) {
      lVar15 = (*(long *)(((unsigned char *)self) + 0x528) - lVar9) * 0x20000000 >> 0x20;
      do {
        lVar15 = lVar15 + -1;
        pRVar7 = (Ref *)(*(Ref **)(lVar9 + lVar15 * 8));
        lift_icall((void *)(*(long *)((unsigned char *)self) + 0x270), self,pRVar7,1);
        plVar10 = (long *)(*(long **)(((unsigned char *)self) + 0x520));
        plVar11 = (long *)(*(long **)(((unsigned char *)self) + 0x528));
        if (plVar10 != plVar11) {
          if ((Ref *)*plVar10 != pRVar7) {
            do {
              if (plVar11 + -1 == plVar10) goto LAB_00406580;
              plVar1 = (long *)(plVar10 + 1);
              plVar10 = (long *)(plVar10 + 1);
            } while ((Ref *)*plVar1 != pRVar7);
          }
          if (plVar10 != plVar11) {
            __n = (long)plVar11 - (long)(plVar10 + 1);
            if (__n != 0) {
              memmove(plVar10,plVar10 + 1,__n);
            }
            *(long **)(((unsigned char *)self) + 0x528) = plVar10 + ((long)__n >> 3);
            cocos2d_Ref_release(pRVar7);
          }
        }
LAB_00406580:
        if (lVar15 <= param_1) break;
        lVar9 = *(long *)this_00;
      } while( true );
    }
    puVar6 = (decltype(puVar6))lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
    uVar5 = (decltype(uVar5))lift_load(&_UNK_009c93a8, 0, 8);
    uVar17 = (decltype(uVar17))lift_load(&_DAT_009c93a0, 0, 8);
    if (0 < param_1) {
      uVar12 = 0;
      uVar18 = (decltype(uVar18))NEON_fmov(0x3f800000,4);
      do {
        uVar20 = *(undefined8 *)(puVar6 + 0x28);
        uVar19 = *(undefined8 *)(puVar6 + 0x20);
        uVar21 = *(undefined8 *)(puVar6 + 0x30);
        uVar23 = *(undefined8 *)(puVar6 + 8);
        uVar22 = *(undefined8 *)puVar6;
        uVar25 = *(undefined8 *)(puVar6 + 0x18);
        uVar24 = *(undefined8 *)(puVar6 + 0x10);
        lVar9 = *(long *)(*(long *)this_00 + uVar12 * 8);
        uVar12 = uVar12 + 1;
        *(undefined8 *)(lVar9 + 0x538) = *(undefined8 *)(puVar6 + 0x38);
        *(undefined8 *)(lVar9 + 0x530) = uVar21;
        *(undefined8 *)(lVar9 + 0x528) = uVar20;
        *(undefined8 *)(lVar9 + 0x520) = uVar19;
        *(undefined8 *)(lVar9 + 0x518) = uVar25;
        *(undefined8 *)(lVar9 + 0x510) = uVar24;
        *(undefined8 *)(lVar9 + 0x508) = uVar23;
        *(undefined8 *)(lVar9 + 0x500) = uVar22;
        *(undefined8 *)(lVar9 + 0x548) = 0;
        *(undefined8 *)(lVar9 + 0x540) = 0;
        *(undefined8 *)(lVar9 + 0x558) = 0;
        *(undefined8 *)(lVar9 + 0x550) = 0;
        *(undefined8 *)(lVar9 + 0x560) = 0;
        *(undefined8 *)(lVar9 + 0x568) = uVar18;
        *(undefined4 *)(lVar9 + 0x570) = 0xff;
        *(undefined8 *)(lVar9 + 0x57c) = uVar5;
        *(undefined8 *)(lVar9 + 0x574) = uVar17;
        *(undefined8 *)(lVar9 + 0x584) = 0x3f80000000000000;
        *(undefined4 *)(lVar9 + 0x58c) = 0x3f800000;
        *(undefined8 *)(lVar9 + 0x590) = 0;
        *(undefined8 *)(lVar9 + 0x597) = 0;
        *(undefined8 *)(lVar9 + 0x5a8) = 0;
        *(undefined8 *)(lVar9 + 0x5a0) = 0;
        *(undefined8 *)(lVar9 + 0x5b8) = 0;
        *(undefined8 *)(lVar9 + 0x5b0) = 0;
        *(undefined8 *)(lVar9 + 0x5c8) = 0;
        *(undefined8 *)(lVar9 + 0x5c0) = 0;
        *(undefined4 *)(lVar9 + 0x5d0) = 0;
        *(undefined1 *)(lVar9 + 0x5d4) = 1;
      } while ((uint)param_1 != uVar12);
    }
  }
  plVar10 = (long *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x230), self);
  puVar3 = (undefined8 *)plVar10[1];
  for (puVar13 = (undefined8 *)*plVar10; puVar13 != puVar3; puVar13 = puVar13 + 1) {
    lift_icall((void *)(*(long *)*puVar13 + 0x160), (long *)*puVar13,0);
  }
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_allocParts(0x306380UL, (void *)static_cast<void (*)(Player *, int, bool)>(&ss_Player_allocParts));
