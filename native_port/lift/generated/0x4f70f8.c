#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawCh @ 0x4f70f8

/* XpFont_drawCh(unsigned long*, unsigned char*&, float, float, float, float, unsigned int) */

float __thiscall
XpFont_drawCh(XpFont *self,ulong *param_1,uchar **param_2,float param_3,float param_4,float param_5
              ,float param_6,uint param_7)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  ushort uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  undefined4 uVar17;
  long lVar18;
  ChFontTable *this_00;
  ulong uVar19;
  long lVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  float fVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  ushort uVar29;
  float fVar30;
  ushort uVar31;
  float fVar32;
  
  lVar18 = (decltype(lVar18))FontCharResource_getChFontTableInfo(*(uint *)self);
  fVar21 = 0.0;
  if (((lVar18 != 0) && (*(long *)(((unsigned char *)self) + 0x30) != 0)) &&
     (this_00 = (ChFontTable *)FontCharResource_searchChFontTable(param_7,*(uint *)self),
     this_00 != (ChFontTable *)0x0)) {
    uVar8 = *(ushort *)(lVar18 + 8);
    uVar9 = *(ushort *)(lVar18 + 0xc);
    uVar10 = *(ushort *)(lVar18 + 10);
    fVar21 = (float)NEON_ucvtf((uint)*(ushort *)(((unsigned char *)this_00) + 0xc));
    uVar11 = *(ushort *)(lVar18 + 0xe);
    uVar4 = *(uint *)(((unsigned char *)this_00) + 4);
    uVar31 = *(ushort *)(((unsigned char *)this_00) + 0xe);
    uVar12 = *(ushort *)(((unsigned char *)this_00) + 8);
    uVar13 = *(ushort *)(((unsigned char *)this_00) + 10);
    fVar27 = fVar21 * 0.38;
    if (param_7 != 0x20) {
      fVar27 = fVar21;
    }
    uVar29 = uVar9;
    if (*(ushort *)(lVar18 + 0x10) != 0) {
      uVar29 = *(ushort *)(lVar18 + 0x10);
    }
    fVar27 = fVar27 + 2.0;
    uVar1 = uVar11;
    if (*(ushort *)(lVar18 + 0x12) != 0) {
      uVar1 = *(ushort *)(lVar18 + 0x12);
    }
    fVar21 = param_5 / (float)uVar29;
    uVar17 = (decltype(uVar17))cocos2d_Texture2D_getName(*(Texture2D **)(((unsigned char *)self) + 0x30));
    uVar5 = *(uint *)(((unsigned char *)self) + 0xc);
    uVar2 = *(uint *)(((unsigned char *)self) + 4);
    iVar3 = *(int *)(((unsigned char *)self) + 8);
    uVar6 = *(uint *)(((unsigned char *)self) + 0x20);
    fVar22 = (float)FontCharResource_ChFontTable_addWidthPreEx(this_00,*(uint *)(((unsigned char *)self) + 0x28),(float)uVar29,true);
    uVar29 = *(ushort *)(((unsigned char *)this_00) + 10);
    fVar23 = (float)FontCharResource_ChFontTable_addHeight(this_00,0);
    uVar19 = (decltype(uVar19))xpLibgpu_FrameIsDraw();
    if ((uVar19 & 1) != 0) {
      uVar14 = 0;
      if (uVar9 != 0) {
        uVar14 = (uint)uVar8 / (uint)uVar9;
      }
      uVar15 = 0;
      if (uVar11 != 0) {
        uVar15 = (uint)uVar10 / (uint)uVar11;
      }
      uVar15 = uVar15 * uVar14;
      uVar16 = 0;
      if (uVar15 != 0) {
        uVar16 = uVar4 / uVar15;
      }
      uVar4 = uVar4 - uVar16 * uVar15;
      uVar15 = 0;
      if (uVar14 != 0) {
        uVar15 = uVar4 / uVar14;
      }
      fVar24 = (float)NEON_ucvtf((uint)uVar31);
      fVar26 = (float)NEON_ucvtf((uint)uVar29);
      fVar24 = fVar24 + 2.0;
      fVar28 = fVar24 * (param_6 / (float)uVar1);
      fVar30 = fVar21 * (fVar22 + 0.0 + -1.0) + param_3;
      fVar32 = (param_6 / (float)uVar1) * (fVar23 + fVar26 + -1.0) + param_4;
      uVar2 = uVar2 | iVar3 << 0x18;
      fVar23 = (float)((uint)uVar13 + uVar15 * uVar11) + -1.0;
      fVar26 = (float)((uint)uVar12 + (uVar4 - uVar15 * uVar14) * (uint)uVar9) + -1.0;
      lVar20 = xpSetPrimPolyBoxGT4FP
                         (param_1,param_2,uVar6 & 0x1f | (uVar5 & 3) << 5 | 0x100,
                          *(uint *)(((unsigned char *)self) + 0x24),uVar2,uVar2,uVar2,uVar2,fVar30,fVar32,
                          fVar27 * fVar21,fVar28,fVar26,fVar23,fVar27,fVar24,0,*(int *)(((unsigned char *)self) + 0x10)
                         );
      uVar7 = *(undefined4 *)(lVar18 + 8);
      *(undefined8 *)(lVar20 + 0x70) = 0;
      *(ushort *)(lVar20 + 0xc) = *(ushort *)(lVar20 + 0xc) | 0x80;
      *(undefined4 *)(lVar20 + 0x68) = uVar17;
      *(undefined4 *)(lVar20 + 0x60) = uVar7;
      if (*(float *)(((unsigned char *)self) + 0x14) != 0.0) {
        uVar4 = *(uint *)(((unsigned char *)self) + 4);
        fVar25 = fVar21 * *(float *)(((unsigned char *)self) + 0x14);
        lVar20 = xpSetPrimPolyBoxGT4FP
                           (param_1,param_2,uVar6 & 0x1f | 0x100,*(uint *)(((unsigned char *)self) + 0x24),uVar4,uVar4,
                            uVar4,uVar4,fVar30 + fVar25,fVar32 + fVar25,fVar27 * fVar21,fVar28,
                            fVar26,fVar23,fVar27,fVar24,0,(uint)(*(int *)(((unsigned char *)self) + 0x10) << 6) / 0xff)
        ;
        uVar7 = *(undefined4 *)(lVar18 + 8);
        *(undefined8 *)(lVar20 + 0x70) = 0;
        *(ushort *)(lVar20 + 0xc) = *(ushort *)(lVar20 + 0xc) | 0x80;
        *(undefined4 *)(lVar20 + 0x68) = uVar17;
        *(undefined4 *)(lVar20 + 0x60) = uVar7;
      }
    }
    fVar21 = fVar21 * (fVar27 + -2.0 + fVar22 + 0.0 + *(float *)(((unsigned char *)self) + 0x14) + 0.0);
  }
  return fVar21;
}


static lift_fn_register lift_reg_XpFont_drawCh(0x3f70f8UL, (void *)static_cast<float (*)(XpFont *, ulong *, uchar **, float, float, float, float, uint)>(&XpFont_drawCh));
