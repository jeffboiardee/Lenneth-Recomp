#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long NEON_ucvtf(...);
// updateParticle @ 0x4110e8

/* ss_SsEffectEmitter_updateParticle(float, particleDrawData*, bool) */

void __thiscall
ss_SsEffectEmitter_updateParticle(SsEffectEmitter *self,float param_1,particleDrawData *param_2,bool param_3)

{
  uint uVar1;
  uint uVar2;
  unsigned char SVar3;
  int iVar4;
  ulong uVar5;
  ulong uVar6;
  uint uVar7;
  float fVar8;
  float fVar9;
  double dVar10;
  float fVar11;
  float fVar12;
  undefined8 uVar13;
  float fVar14;
  lift_vreg auVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  undefined8 uVar19;
  float fVar20;
  float fVar21;
  float fVar22;
  float fVar23;
  float fVar24;
  uint uVar25;
  float fVar26;
  float fVar27;
  float fVar28;
  undefined8 local_90;
  undefined8 uStack_88;
  undefined8 local_80;
  undefined4 uStack_78;
  undefined4 local_74;
  undefined4 uStack_70;
  undefined8 uStack_6c;
  float local_58;
  float local_54;
  
  iVar4 = *(int *)(((unsigned char *)param_2) + 0xc) - *(int *)(((unsigned char *)param_2) + 8);
  if (iVar4 == 0) {
    return;
  }
  uVar6 = *(ulong *)(((unsigned char *)self) + 0x210);
  uVar5 = 0;
  if (uVar6 != 0) {
    uVar5 = (ulong)(long)*(int *)param_2 / uVar6;
  }
  fVar26 = (float)iVar4;
  uVar25 = *(int *)(((unsigned char *)self) + 0x184) +
           (int)*(undefined8 *)
                 (*(long *)(((unsigned char *)self) + 0x1d8) + ((long)*(int *)param_2 - uVar5 * uVar6) * 8) +
           *(int *)(((unsigned char *)param_2) + 4) + *(int *)(((unsigned char *)self) + 0x188);
  uVar25 = uVar25 ^ uVar25 * 0x2000;
  uVar25 = uVar25 ^ uVar25 >> 0x11;
  uVar25 = uVar25 ^ uVar25 << 0xf;
  uVar7 = uVar25 ^ uVar25 << 0xd;
  uVar7 = uVar7 ^ uVar7 >> 0x11;
  uVar7 = uVar7 ^ uVar7 << 0xf;
  fVar20 = param_1 - (float)*(int *)(((unsigned char *)param_2) + 8);
  fVar27 = *(float *)(((unsigned char *)self) + 0xa8) +
           *(float *)(((unsigned char *)self) + 0xac) * ((float)(uVar7 >> 9 | 0x3f800000) + -1.0);
  *(uint *)(((unsigned char *)self) + 0x180) = uVar7;
  if (((unsigned char *)self)[0xf8] == (unsigned char)0x0) {
    fVar9 = 0.0;
  }
  else {
    uVar7 = uVar7 ^ uVar7 << 0xd;
    uVar7 = uVar7 ^ uVar7 >> 0x11;
    fVar9 = fVar27;
    if (fVar27 <= 0.0) {
      fVar9 = 0.1;
    }
    uVar7 = uVar7 ^ uVar7 << 0xf;
    fVar9 = fVar20 * ((*(float *)(((unsigned char *)self) + 0xfc) +
                      ((float)(uVar7 >> 9 | 0x3f800000) + -1.0) * *(float *)(((unsigned char *)self) + 0x100)) /
                     (float)((double)(fVar9 * fVar26 * 0.2) * DAT_009ca4b8));
    *(uint *)(((unsigned char *)self) + 0x180) = uVar7;
  }
  sincosf(*(float *)(((unsigned char *)self) + 0xb0) +
          *(float *)(((unsigned char *)self) + 0xb4) * ((float)(uVar25 >> 9 | 0x3f800000) + -1.0) +
          *(float *)(((unsigned char *)self) + 0xb4) * -0.5 + fVar9,&local_54,&local_58);
  fVar9 = 1.0;
  if (((unsigned char *)self)[0x164] == (unsigned char)0x0) {
    fVar8 = fVar27 * local_58 * fVar20;
    fVar27 = fVar27 * local_54 * fVar20;
    SVar3 = ((unsigned char *)self)[0xb8];
  }
  else {
    uVar7 = uVar7 ^ uVar7 << 0xd;
    uVar7 = uVar7 ^ uVar7 >> 0x11;
    uVar7 = uVar7 ^ uVar7 << 0xf;
    fVar16 = (*(float *)(((unsigned char *)self) + 0x168) +
             *(float *)(((unsigned char *)self) + 0x16c) * ((float)(uVar7 >> 9 | 0x3f800000) + -1.0)) / fVar26;
    fVar8 = (fVar27 * local_58 + fVar20 * local_58 * fVar16) * (fVar20 + 1.0) * 0.5;
    fVar27 = (fVar20 * local_54 * fVar16 + fVar27 * local_54) * (fVar20 + 1.0) * 0.5;
    *(uint *)(((unsigned char *)self) + 0x180) = uVar7;
    SVar3 = ((unsigned char *)self)[0xb8];
  }
  if (SVar3 != (unsigned char)0x0) {
    auVar15 = NEON_fmov_v(0x3fe0000000000000,8);
    fVar8 = (float)((double)lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0xbc)) * LIFT_LANE(auVar15, 0, 8) *
                    (double)(fVar20 * fVar20) + (double)fVar8);
    fVar27 = (float)((double)lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0xbc))) * LIFT_LANE(auVar15, 8, 8) *
                     (double)(fVar20 * fVar20) + (double)fVar27);
  }
  uVar13 = (decltype(uVar13))NEON_fmov(0xbf800000,4);
  fVar16 = lift_f32hi((uint64_t)(uVar13));
  if (((unsigned char *)self)[0xc4] == (unsigned char)0x0) {
    fVar11 = 0.0;
    fVar12 = 0.0;
  }
  else {
    uVar7 = uVar7 ^ uVar7 << 0xd;
    uVar7 = uVar7 ^ uVar7 >> 0x11;
    uVar7 = uVar7 ^ uVar7 << 0xf;
    uVar25 = uVar7 ^ uVar7 << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    fVar11 = lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 200)) +
             lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0xd0)) *
             ((float)(uVar7 >> 9 | 0x3f800000) + lift_f32lo((uint64_t)(uVar13)));
    fVar12 = lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 200))) +
             lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0xd0))) *
             ((float)(uVar25 >> 9 | 0x3f800000) + fVar16);
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
  }
  *(undefined4 *)(((unsigned char *)param_2) + 0x18) = 0;
  if (((unsigned char *)self)[0xd8] != (unsigned char)0x0) {
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
    *(float *)(((unsigned char *)param_2) + 0x18) =
         *(float *)(((unsigned char *)self) + 0xdc) +
         *(float *)(((unsigned char *)self) + 0xe0) * ((float)(uVar25 >> 9 | 0x3f800000) + -1.0);
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    fVar14 = *(float *)(((unsigned char *)self) + 0xe4) +
             *(float *)(((unsigned char *)self) + 0xe8) * ((float)(uVar25 >> 9 | 0x3f800000) + -1.0);
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
    if (((unsigned char *)self)[0xec] == (unsigned char)0x0) {
      fVar14 = fVar20 * fVar14;
    }
    else {
      fVar17 = *(float *)(((unsigned char *)self) + 0xf4) * fVar26;
      if (fVar17 == 0.0) {
        fVar14 = fVar20 * fVar14 * *(float *)(((unsigned char *)self) + 0xf0);
      }
      else {
        fVar21 = fVar20 - fVar17;
        fVar18 = fVar17;
        if (fVar20 <= fVar17) {
          fVar18 = fVar20;
        }
        fVar17 = fVar14 + fVar18 * ((fVar14 * *(float *)(((unsigned char *)self) + 0xf0) - fVar14) / fVar17);
        if (fVar21 <= 0.0) {
          fVar21 = 0.0;
        }
        fVar14 = fVar21 * fVar17 + ((fVar18 + 1.0) * (fVar14 + fVar17) * 0.5 - fVar14);
      }
    }
    *(float *)(((unsigned char *)param_2) + 0x18) = fVar14 + *(float *)(((unsigned char *)param_2) + 0x18);
  }
  *(undefined4 *)(((unsigned char *)param_2) + 0x20) = 0xffffffff;
  if (((unsigned char *)self)[0x104] != (unsigned char)0x0) {
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    fVar17 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x10c]);
    fVar14 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x108]);
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
    ((unsigned char *)param_2)[0x23] = SUB41((int)(((float)(uVar25 >> 9 | 0x3f800000) + -1.0) * fVar17 + fVar14),0);
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    fVar17 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x109]);
    fVar14 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x105]);
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
    ((unsigned char *)param_2)[0x20] = SUB41((int)(((float)(uVar25 >> 9 | 0x3f800000) + -1.0) * fVar17 + fVar14),0);
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    fVar17 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x10a]);
    fVar14 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x106]);
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
    ((unsigned char *)param_2)[0x21] = SUB41((int)(((float)(uVar25 >> 9 | 0x3f800000) + -1.0) * fVar17 + fVar14),0);
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    fVar17 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x10b]);
    fVar14 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x107]);
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
    ((unsigned char *)param_2)[0x22] = SUB41((int)(((float)(uVar25 >> 9 | 0x3f800000) + -1.0) * fVar17 + fVar14),0);
  }
  fVar26 = fVar20 / fVar26;
  if (((unsigned char *)self)[0x10d] != (unsigned char)0x0) {
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    uVar7 = uVar25 ^ uVar25 << 0xd;
    fVar21 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x115]);
    uVar7 = uVar7 ^ uVar7 >> 0x11;
    fVar18 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x111]);
    uVar7 = uVar7 ^ uVar7 << 0xf;
    uVar1 = uVar7 ^ uVar7 << 0xd;
    uVar1 = uVar1 ^ uVar1 >> 0x11;
    fVar14 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x112]);
    uVar1 = uVar1 ^ uVar1 << 0xf;
    fVar23 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x10e]);
    uVar2 = uVar1 ^ uVar1 << 0xd;
    uVar2 = uVar2 ^ uVar2 >> 0x11;
    uVar2 = uVar2 ^ uVar2 << 0xf;
    fVar22 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x113]);
    *(uint *)(((unsigned char *)self) + 0x180) = uVar2;
    fVar28 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x10f]);
    fVar24 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x114]);
    fVar17 = (float)NEON_ucvtf((uint)((unsigned char *)self)[0x110]);
    ((unsigned char *)param_2)[0x23] =
         SUB41((int)(fVar26 * (float)(int)((int)(((float)(uVar25 >> 9 | 0x3f800000) + -1.0) * fVar21
                                                + fVar18) - (uint)(byte)((unsigned char *)param_2)[0x23]) +
                    (float)(byte)((unsigned char *)param_2)[0x23]),0);
    ((unsigned char *)param_2)[0x20] =
         SUB41((int)(fVar26 * (float)(int)((int)(((float)(uVar7 >> 9 | 0x3f800000) + -1.0) * fVar14
                                                + fVar23) - (uint)(byte)((unsigned char *)param_2)[0x20]) +
                    (float)(byte)((unsigned char *)param_2)[0x20]),0);
    ((unsigned char *)param_2)[0x21] =
         SUB41((int)(fVar26 * (float)(int)((int)(((float)(uVar1 >> 9 | 0x3f800000) + -1.0) * fVar22
                                                + fVar28) - (uint)(byte)((unsigned char *)param_2)[0x21]) +
                    (float)(uint)(byte)((unsigned char *)param_2)[0x21]),0);
    ((unsigned char *)param_2)[0x22] =
         SUB41((int)(fVar26 * (float)(int)((int)(((float)(uVar2 >> 9 | 0x3f800000) + -1.0) * fVar24
                                                + fVar17) - (uint)(byte)((unsigned char *)param_2)[0x22]) +
                    (float)(byte)((unsigned char *)param_2)[0x22]),0);
  }
  if (((unsigned char *)self)[0x158] == (unsigned char)0x0) goto LAB_00411774;
  fVar14 = *(float *)(((unsigned char *)self) + 0x15c);
  fVar17 = fVar26 * 100.0;
  if (fVar14 <= fVar17) {
    fVar14 = *(float *)(((unsigned char *)self) + 0x160);
    if (fVar17 <= fVar14) goto LAB_00411774;
    if (100.0 <= fVar14) {
      ((unsigned char *)param_2)[0x23] = (unsigned char)0x0;
      goto LAB_00411774;
    }
    uVar25 = (uint)(byte)((unsigned char *)param_2)[0x23];
    fVar14 = (fVar17 - fVar14) / (100.0 - fVar14);
    if (1.0 < fVar14) {
      fVar14 = 1.0;
    }
  }
  else {
    uVar25 = (uint)(byte)((unsigned char *)param_2)[0x23];
    fVar14 = (fVar14 - fVar17) / fVar14;
  }
  fVar17 = (float)NEON_ucvtf(uVar25);
  ((unsigned char *)param_2)[0x23] = SUB41((int)((1.0 - fVar14) * fVar17),0);
LAB_00411774:
  uVar19 = (decltype(uVar19))NEON_fmov(0x3f800000,4);
  *(undefined8 *)(((unsigned char *)param_2) + 0x24) = uVar19;
  if (((unsigned char *)self)[0x116] != (unsigned char)0x0) {
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
    *(float *)(((unsigned char *)param_2) + 0x24) =
         *(float *)(((unsigned char *)self) + 0x98) +
         *(float *)(((unsigned char *)self) + 0x118) * ((float)(uVar25 >> 9 | 0x3f800000) + -1.0);
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
    *(float *)(((unsigned char *)param_2) + 0x28) =
         *(float *)(((unsigned char *)self) + 0x9c) +
         *(float *)(((unsigned char *)self) + 0x11c) * ((float)(uVar25 >> 9 | 0x3f800000) + -1.0);
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    fVar9 = *(float *)(((unsigned char *)self) + 0x120) +
            *(float *)(((unsigned char *)self) + 0x124) * ((float)(uVar25 >> 9 | 0x3f800000) + -1.0);
    *(uint *)(((unsigned char *)self) + 0x180) = uVar25;
  }
  if (((unsigned char *)self)[0x128] == (unsigned char)0x0) {
    uVar13 = *(undefined8 *)(((unsigned char *)param_2) + 0x24);
  }
  else {
    uVar25 = *(uint *)(((unsigned char *)self) + 0x180) ^ *(uint *)(((unsigned char *)self) + 0x180) << 0xd;
    uVar25 = uVar25 ^ uVar25 >> 0x11;
    uVar25 = uVar25 ^ uVar25 << 0xf;
    uVar7 = uVar25 ^ uVar25 << 0xd;
    uVar7 = uVar7 ^ uVar7 >> 0x11;
    uVar7 = uVar7 ^ uVar7 << 0xf;
    uVar1 = uVar7 ^ uVar7 << 0xd;
    fVar14 = (float)CONCAT13((char)((ulong)uVar19 >> 0x18),
                             CONCAT12((byte)(uVar25 >> 0x19) | (byte)((ulong)uVar19 >> 0x10),
                                      CONCAT11((byte)((uint3)(uVar25 >> 9) >> 8) |
                                               (byte)((ulong)uVar19 >> 8),
                                               (byte)(uVar25 >> 9) | (byte)uVar19)));
    uVar1 = uVar1 ^ uVar1 >> 0x11;
    uVar1 = uVar1 ^ uVar1 << 0xf;
    *(uint *)(((unsigned char *)self) + 0x180) = uVar1;
    fVar17 = lift_f32lo(*(undefined8 *)(((unsigned char *)param_2) + 0x24));
    fVar18 = lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)param_2) + 0x24)));
    uVar13 = (decltype(uVar13))CONCAT44(fVar18 + ((lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 300))) +
                                lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x134))) *
                                ((float)(CONCAT17((char)((ulong)uVar19 >> 0x38),
                                                  CONCAT16((byte)(uVar7 >> 0x19) |
                                                           (byte)((ulong)uVar19 >> 0x30),
                                                           CONCAT15((byte)((uint3)(uVar7 >> 9) >> 8)
                                                                    | (byte)((ulong)uVar19 >> 0x28),
                                                                    CONCAT14((byte)(uVar7 >> 9) |
                                                                             (byte)((ulong)uVar19 >>
                                                                                   0x20),fVar14))))
                                        >> 0x20) + fVar16)) - fVar18) * fVar26,
                      fVar17 + ((lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 300)) +
                                lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x134)) * (fVar14 + lift_f32lo((uint64_t)(uVar13)))) -
                               fVar17) * fVar26);
    fVar9 = fVar9 + fVar26 * ((*(float *)(((unsigned char *)self) + 0x13c) +
                              *(float *)(((unsigned char *)self) + 0x140) * ((float)(uVar1 >> 9 | 0x3f800000) + -1.0))
                             - fVar9);
    *(undefined8 *)(((unsigned char *)param_2) + 0x24) = uVar13;
  }
  *(ulong *)(((unsigned char *)param_2) + 0x24) =
       CONCAT44(lift_f32hi((uint64_t)(uVar13)) * fVar9,lift_f32lo((uint64_t)(uVar13)) * fVar9);
  fVar9 = fVar8 + fVar11 + *(float *)(((unsigned char *)self) + 0x1e0);
  *(float *)(((unsigned char *)param_2) + 0x10) = fVar9;
  fVar27 = fVar27 + fVar12 + *(float *)(((unsigned char *)self) + 0x1e4);
  *(float *)(((unsigned char *)param_2) + 0x14) = fVar27;
  if (((unsigned char *)self)[0x148] != (unsigned char)0x0) {
    fVar14 = 0.0;
    fVar11 = lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x14c)) - (fVar11 + lift_f32lo(*(undefined8 *)(((unsigned char *)self) + 0x1e0)));
    fVar12 = lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x14c))) -
             (fVar12 + lift_f32hi((uint64_t)(*(undefined8 *)(((unsigned char *)self) + 0x1e0))));
    fVar16 = *(float *)(((unsigned char *)self) + 0x154);
    fVar17 = SQRT(fVar11 * fVar11 + fVar12 * fVar12);
    fVar8 = 0.0;
    if (fVar17 != 0.0) {
      fVar8 = 1.0 / fVar17;
    }
    if (fVar16 <= 0.0) {
      fVar27 = fVar27 + fVar20 * fVar16 * fVar12 * fVar8;
      *(float *)(((unsigned char *)param_2) + 0x10) = fVar9 + fVar20 * fVar16 * fVar11 * fVar8;
    }
    else {
      fVar17 = (fVar17 / fVar16) * 0.9;
      if ((float)(int)fVar17 <= fVar20) {
        fVar20 = fVar17 * 0.9;
      }
      fVar9 = fVar9 + fVar11 * fVar8 * fVar16 * fVar20;
      fVar27 = fVar27 + fVar12 * fVar8 * fVar16 * fVar20;
      *(ulong *)(((unsigned char *)param_2) + 0x10) = CONCAT44(fVar27,fVar9);
      if (fVar17 != 0.0) {
        dVar10 = (double)fVar17;
        if (fVar20 <= fVar17) {
          dVar10 = (double)fVar20;
        }
        dVar10 = dVar10 / (double)fVar17;
        fVar14 = (float)(dVar10 * DAT_009ca4c0 * (dVar10 + -2.0) + 0.0);
      }
      fVar14 = fVar26 * 0.1 + fVar14;
      *(float *)(((unsigned char *)param_2) + 0x10) = fVar9 + fVar14 * (*(float *)(((unsigned char *)self) + 0x14c) - fVar9);
      fVar27 = fVar27 + fVar14 * (*(float *)(((unsigned char *)self) + 0x150) - fVar27);
    }
    *(float *)(((unsigned char *)param_2) + 0x14) = fVar27;
  }
  *(undefined4 *)(((unsigned char *)param_2) + 0x1c) = 0;
  if ((((unsigned char *)self)[0x170] != (unsigned char)0x0) && (!param_3)) {
    uStack_6c = *(undefined8 *)(((unsigned char *)param_2) + 0x24);
    uStack_88 = *(undefined8 *)(((unsigned char *)param_2) + 8);
    local_90 = *(undefined8 *)param_2;
    local_80 = *(undefined8 *)(((unsigned char *)param_2) + 0x10);
    uStack_70 = (undefined4)((ulong)*(undefined8 *)(((unsigned char *)param_2) + 0x1c) >> 0x20);
    uStack_78 = (undefined4)*(undefined8 *)(((unsigned char *)param_2) + 0x18);
    local_74 = (undefined4)((ulong)*(undefined8 *)(((unsigned char *)param_2) + 0x18) >> 0x20);
    ss_SsEffectEmitter_updateParticle(self,param_1 + 1.0,(particleDrawData *)&local_90,true);
    fVar27 = *(float *)(((unsigned char *)param_2) + 0x10) - lift_f32lo((uint64_t)(local_80));
    fVar26 = *(float *)(((unsigned char *)param_2) + 0x14) - (*(uint32_t *)((char *)&local_80 + 4));
    fVar9 = SQRT(fVar27 * fVar27 + fVar26 * fVar26);
    fVar20 = 0.0;
    if (fVar9 != 0.0) {
      fVar20 = 1.0 / fVar9;
    }
    fVar9 = fVar27 * fVar20 + fVar26 * fVar20 * 0.0;
    if (1.0 < fVar9) {
      fVar9 = 1.0;
    }
    if (fVar9 <= -1.0) {
      fVar9 = -1.0;
    }
    fVar8 = acosf(fVar9);
    fVar9 = 6.2831855 - fVar8;
    if (0.0 <= fVar26 * fVar20 - fVar27 * fVar20 * 0.0) {
      fVar9 = fVar8;
    }
    *(float *)(((unsigned char *)param_2) + 0x1c) =
         (float)((double)*(float *)(((unsigned char *)self) + 0x174) * lift_load(&DAT_009ca358, 0, 8) + (double)fVar9 + DAT_009ca4c8);
  }
  return;
}


static lift_fn_register lift_reg_ss_SsEffectEmitter_updateParticle(0x3110e8UL, (void *)static_cast<void (*)(SsEffectEmitter *, float, particleDrawData *, bool)>(&ss_SsEffectEmitter_updateParticle));
