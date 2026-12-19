#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// inverse @ 0x833798

/* cocos2d_Mat4_inverse() */

void __thiscall cocos2d_Mat4_inverse__0x833798(Mat4 *self)

{
  long lVar1;
  float fVar2;
  float fVar3;
  float fVar4;
  float fVar5;
  float fVar6;
  float fVar7;
  float fVar8;
  float fVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  float fVar29;
  float fVar30;
  float fVar31;
  float local_b0;
  float fStack_ac;
  float fStack_a8;
  float fStack_a4;
  float local_a0;
  float fStack_9c;
  float local_98;
  float fStack_94;
  float local_90;
  float fStack_8c;
  float fStack_88;
  float fStack_84;
  float local_80;
  float fStack_7c;
  float local_78;
  float fStack_74;
  long local_68;
  
  lVar1 = tpidr_el0;
  local_68 = *(long *)(lVar1 + 0x28);
  fVar11 = *(float *)(((unsigned char *)self) + 0x10);
  fVar4 = *(float *)(((unsigned char *)self) + 0x14);
  fVar7 = *(float *)self;
  fVar6 = *(float *)(((unsigned char *)self) + 4);
  fVar2 = *(float *)(((unsigned char *)self) + 0x18);
  fVar9 = *(float *)(((unsigned char *)self) + 0x1c);
  fVar8 = *(float *)(((unsigned char *)self) + 8);
  fVar10 = *(float *)(((unsigned char *)self) + 0xc);
  fVar25 = *(float *)(((unsigned char *)self) + 0x30);
  fVar19 = *(float *)(((unsigned char *)self) + 0x34);
  fVar22 = *(float *)(((unsigned char *)self) + 0x20);
  fVar20 = *(float *)(((unsigned char *)self) + 0x24);
  fVar18 = *(float *)(((unsigned char *)self) + 0x38);
  fVar24 = *(float *)(((unsigned char *)self) + 0x3c);
  fVar23 = *(float *)(((unsigned char *)self) + 0x28);
  fVar26 = *(float *)(((unsigned char *)self) + 0x2c);
  fVar3 = fVar7 * fVar4 - fVar6 * fVar11;
  fVar28 = fVar7 * fVar9 - fVar11 * fVar10;
  fVar31 = fVar6 * fVar2 - fVar4 * fVar8;
  fVar30 = fVar6 * fVar9 - fVar4 * fVar10;
  fVar29 = fVar8 * fVar9 - fVar2 * fVar10;
  fVar16 = fVar22 * fVar19 - fVar20 * fVar25;
  fVar12 = fVar22 * fVar18 - fVar25 * fVar23;
  fVar13 = fVar22 * fVar24 - fVar25 * fVar26;
  fVar5 = fVar7 * fVar2 - fVar11 * fVar8;
  fVar17 = fVar20 * fVar24 - fVar19 * fVar26;
  fVar14 = fVar23 * fVar24 - fVar18 * fVar26;
  fVar15 = fVar20 * fVar18 - fVar19 * fVar23;
  fVar21 = fVar29 * fVar16 +
           ((fVar31 * fVar13 + fVar28 * fVar15 + (fVar3 * fVar14 - fVar5 * fVar17)) -
           fVar30 * fVar12);
  fVar27 = ABS(fVar21);
  if (2e-37 < fVar27) {
    local_b0 = CONCAT44((fVar8 * fVar17 - fVar6 * fVar14) - fVar10 * fVar15,
                         fVar9 * fVar15 + (fVar4 * fVar14 - fVar2 * fVar17));
    _fStack_a8 = CONCAT44((fVar30 * fVar23 - fVar29 * fVar20) - fVar31 * fVar26,
                          (fVar19 * fVar29 - fVar30 * fVar18) + fVar31 * fVar24);
    local_a0 = CONCAT44(fVar10 * fVar12 + (fVar7 * fVar14 - fVar8 * fVar13),
                         (fVar2 * fVar13 - fVar11 * fVar14) - fVar9 * fVar12);
    local_98 = CONCAT44((fVar22 * fVar29 - fVar28 * fVar23) + fVar5 * fVar26,
                         (fVar28 * fVar18 - fVar29 * fVar25) - fVar5 * fVar24);
    local_90 = CONCAT44((fVar6 * fVar13 - fVar7 * fVar17) - fVar10 * fVar16,
                         fVar9 * fVar16 + (fVar11 * fVar17 - fVar4 * fVar13));
    _fStack_88 = CONCAT44((fVar28 * fVar20 - fVar22 * fVar30) - fVar3 * fVar26,
                          (fVar30 * fVar25 - fVar19 * fVar28) + fVar3 * fVar24);
    local_80 = CONCAT44(fVar8 * fVar16 + (fVar7 * fVar15 - fVar6 * fVar12),
                         (fVar4 * fVar12 - fVar11 * fVar15) - fVar2 * fVar16);
    local_78 = CONCAT44((fVar31 * fVar22 - fVar5 * fVar20) + fVar3 * fVar23,
                         (fVar5 * fVar19 - fVar31 * fVar25) - fVar3 * fVar18);
                    /* try { // try from 00833af8 to 00833aff has its CatchHandler @ 00833b40 */
    cocos2d_MathUtil_multiplyMatrix(&local_b0,1.0 / fVar21,(float *)self);
  }
  if (*(long *)(lVar1 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Mat4_inverse(0x733798UL, (void *)static_cast<void (*)(Mat4 *)>(&cocos2d_Mat4_inverse__0x833798));
