#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateTransform @ 0x81586c

/* cocos2d_Sprite_updateTransform() */

void __thiscall cocos2d_Sprite_updateTransform(Sprite *self)

{
  undefined4 uVar1;
  long lVar2;
  ulong uVar3;
  TextureAtlas *this_00;
  undefined8 *puVar4;
  Mat4 *pMVar5;
  long lVar6;
  float fVar7;
  float fVar8;
  undefined8 uVar9;
  float fVar10;
  float fVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 uStack_40;
  long local_38;
  
  lVar2 = tpidr_el0;
  local_38 = *(long *)(lVar2 + 0x28);
  uVar3 = lift_icall((void *)(*(long *)((unsigned char *)self) + 0x598), self);
  if ((uVar3 & 1) == 0) goto LAB_00815920;
  if (((unsigned char *)self)[0x1e1] == (unsigned char)0x0) {
LAB_008158c4:
    *(undefined4 *)(((unsigned char *)self) + 0x454) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x44c) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x40c) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x404) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x43c) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x434) = 0;
    *(undefined4 *)(((unsigned char *)self) + 0x424) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x41c) = 0;
    *(unsigned char *)((char *)((unsigned char *)self) + 0x2e2) = 0x1;
    this_00 = (TextureAtlas *)(*(TextureAtlas **)(((unsigned char *)self) + 0x2c8));
  }
  else {
    lVar6 = *(long *)(((unsigned char *)self) + 0x178);
    if ((lVar6 == 0) || (lVar6 == *(long *)(((unsigned char *)self) + 0x2d8))) {
      *(unsigned char *)((char *)((unsigned char *)self) + 0x2e2) = 0x0;
      puVar4 = (undefined8 *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3d8), self);
      uVar9 = puVar4[4];
      uVar13 = puVar4[7];
      uVar12 = puVar4[6];
      uVar15 = puVar4[1];
      uVar14 = *puVar4;
      uVar17 = puVar4[3];
      uVar16 = puVar4[2];
      *(undefined8 *)(((unsigned char *)self) + 0x30c) = puVar4[5];
      *(undefined8 *)(((unsigned char *)self) + 0x304) = uVar9;
      *(undefined8 *)(((unsigned char *)self) + 0x31c) = uVar13;
      *(undefined8 *)(((unsigned char *)self) + 0x314) = uVar12;
      *(undefined8 *)(((unsigned char *)self) + 0x2ec) = uVar15;
      *(undefined8 *)(((unsigned char *)self) + 0x2e4) = uVar14;
      *(undefined8 *)(((unsigned char *)self) + 0x2fc) = uVar17;
      *(undefined8 *)(((unsigned char *)self) + 0x2f4) = uVar16;
    }
    else {
      if (*(char *)(lVar6 + 0x2e2) != '\0') goto LAB_008158c4;
      *(unsigned char *)((char *)((unsigned char *)self) + 0x2e2) = 0x0;
      pMVar5 = (Mat4 *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3d8), self);
      cocos2d_Mat4_Mat4((Mat4 *)&local_78,(Mat4 *)(*(long *)(((unsigned char *)self) + 0x178) + 0x2e4));
                    /* try { // try from 00815a84 to 00815a8f has its CatchHandler @ 00815abc */
      cocos2d_Mat4_multiply((Mat4 *)&local_78,pMVar5);
      *(undefined8 *)(((unsigned char *)self) + 0x30c) = uStack_50;
      *(undefined8 *)(((unsigned char *)self) + 0x304) = local_58;
      *(undefined8 *)(((unsigned char *)self) + 0x31c) = uStack_40;
      *(undefined8 *)(((unsigned char *)self) + 0x314) = local_48;
      *(undefined8 *)(((unsigned char *)self) + 0x2ec) = uStack_70;
      *(undefined8 *)(((unsigned char *)self) + 0x2e4) = local_78;
      *(undefined8 *)(((unsigned char *)self) + 0x2fc) = uStack_60;
      *(undefined8 *)(((unsigned char *)self) + 0x2f4) = local_68;
      cocos2d_Mat4_dtor((Mat4 *)&local_78);
    }
    fVar7 = *(float *)(((unsigned char *)self) + 0x3ec);
    fVar10 = *(float *)(((unsigned char *)self) + 0x3f0);
    fVar18 = *(float *)(((unsigned char *)self) + 0x314);
    fVar19 = *(float *)(((unsigned char *)self) + 0x318);
    uVar1 = *(undefined4 *)(((unsigned char *)self) + 0x40);
    fVar22 = fVar7 * *(float *)(((unsigned char *)self) + 0x2e4);
    fVar8 = fVar7 * *(float *)(((unsigned char *)self) + 0x2e8);
    fVar23 = fVar10 * *(float *)(((unsigned char *)self) + 0x2f8);
    fVar11 = fVar10 * -*(float *)(((unsigned char *)self) + 0x2f4);
    fVar20 = (fVar7 + *(float *)(((unsigned char *)self) + 0x3e0)) * *(float *)(((unsigned char *)self) + 0x2e4);
    fVar7 = (fVar7 + *(float *)(((unsigned char *)self) + 0x3e0)) * *(float *)(((unsigned char *)self) + 0x2e8);
    fVar21 = (fVar10 + *(float *)(((unsigned char *)self) + 0x3e4)) * -*(float *)(((unsigned char *)self) + 0x2f4);
    fVar10 = (fVar10 + *(float *)(((unsigned char *)self) + 0x3e4)) * *(float *)(((unsigned char *)self) + 0x2f8);
    *(undefined4 *)(((unsigned char *)self) + 0x424) = uVar1;
    *(undefined4 *)(((unsigned char *)self) + 0x454) = uVar1;
    *(undefined4 *)(((unsigned char *)self) + 0x40c) = uVar1;
    *(float *)(((unsigned char *)self) + 0x420) = fVar19 + fVar8 + fVar23;
    *(float *)(((unsigned char *)self) + 0x41c) = fVar18 + (fVar22 - fVar11);
    *(float *)(((unsigned char *)self) + 0x44c) = fVar18 + (fVar20 - fVar11);
    *(float *)(((unsigned char *)self) + 0x450) = fVar19 + fVar7 + fVar23;
    *(float *)(((unsigned char *)self) + 0x404) = fVar18 + (fVar22 - fVar21);
    *(float *)(((unsigned char *)self) + 0x408) = fVar19 + fVar8 + fVar10;
    *(float *)(((unsigned char *)self) + 0x434) = fVar18 + (fVar20 - fVar21);
    *(float *)(((unsigned char *)self) + 0x438) = fVar19 + fVar7 + fVar10;
    *(undefined4 *)(((unsigned char *)self) + 0x43c) = uVar1;
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5f8), self,((unsigned char *)self) + 0x3d8);
    this_00 = (TextureAtlas *)(*(TextureAtlas **)(((unsigned char *)self) + 0x2c8));
  }
  if (this_00 != (TextureAtlas *)0x0) {
    cocos2d_TextureAtlas_updateQuad(this_00,(V3F_C4B_T2F_Quad *)(((unsigned char *)self) + 0x404),*(long *)(((unsigned char *)self) + 0x2d0));
  }
  *(unsigned char *)((char *)((unsigned char *)self) + 0x2e1) = 0x0;
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x5a0), self,0);
LAB_00815920:
  cocos2d_Node_updateTransform((Node *)self);
  if (*(long *)(lVar2 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Sprite_updateTransform(0x71586cUL, (void *)static_cast<void (*)(Sprite *)>(&cocos2d_Sprite_updateTransform));
