#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FUN_0099e480 @ 0x99e480

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0099e480(long *param_1) LIFT_C_LABEL("FUN_0099e480");
void FUN_0099e480(long *param_1)

{
  ushort *puVar1;
  ulong *puVar2;
  uint uVar3;
  undefined8 uVar4;
  double dVar5;
  undefined8 uVar6;
  double dVar7;
  double dVar8;
  undefined1 auVar9 [14];
  undefined1 auVar10 [14];
  undefined1 auVar11 [14];
  undefined1 auVar12 [14];
  undefined1 auVar13 [14];
  undefined1 auVar14 [14];
  undefined1 auVar15 [14];
  undefined1 auVar16 [14];
  undefined1 auVar17 [14];
  undefined1 auVar18 [14];
  undefined1 auVar19 [14];
  undefined1 auVar20 [14];
  undefined1 auVar21 [14];
  undefined1 auVar22 [14];
  undefined1 auVar23 [12];
  undefined1 auVar24 [12];
  undefined1 auVar25 [14];
  undefined1 auVar26 [14];
  undefined1 auVar27 [14];
  undefined1 auVar28 [14];
  undefined1 auVar29 [14];
  undefined1 auVar30 [14];
  undefined1 auVar31 [14];
  undefined1 auVar32 [14];
  undefined1 auVar33 [14];
  undefined1 auVar34 [14];
  undefined1 auVar35 [14];
  undefined1 auVar36 [14];
  undefined1 auVar37 [14];
  undefined1 auVar38 [14];
  undefined1 auVar39 [14];
  undefined1 auVar40 [14];
  ushort uVar41;
  ushort uVar42;
  ushort uVar43;
  ushort uVar44;
  ushort uVar45;
  ushort uVar46;
  ushort uVar47;
  ushort uVar48;
  ushort uVar49;
  ushort uVar50;
  ushort uVar51;
  ushort uVar52;
  ushort uVar53;
  ushort uVar54;
  ushort uVar55;
  ushort uVar56;
  ushort uVar57;
  ushort uVar58;
  ushort uVar59;
  ushort uVar60;
  ushort uVar61;
  ushort uVar62;
  ushort uVar63;
  ushort uVar64;
  ushort uVar65;
  ushort uVar66;
  ushort uVar67;
  ushort uVar68;
  ushort uVar69;
  ushort uVar70;
  ushort uVar71;
  ushort uVar72;
  undefined8 *puVar73;
  ulong uVar74;
  long lVar75;
  undefined1 (*pauVar76) [12];
  uint uVar77;
  int iVar78;
  uint *puVar79;
  long lVar80;
  int iVar81;
  int iVar82;
  long lVar83;
  undefined8 *puVar84;
  int iVar85;
  int *piVar86;
  int iVar87;
  int iVar88;
  undefined *puVar89;
  float fVar90;
  float fVar91;
  float fVar92;
  float fVar93;
  float fVar94;
  float fVar95;
  float fVar96;
  float fVar97;
  float fVar98;
  float fVar99;
  float fVar100;
  float fVar101;
  float fVar102;
  float fVar104;
  double dVar103;
  double dVar105;
  ulong uVar106;
  float fVar108;
  lift_vreg auVar107;
  float fVar109;
  double dVar110;
  lift_vreg auVar111;
  lift_vreg auVar112;
  float fVar114;
  lift_vreg auVar113;
  ulong uVar115;
  lift_vreg auVar116;
  lift_vreg auVar117;
  lift_vreg auVar118;
  lift_vreg auVar122;
  lift_vreg auVar121;
  lift_vreg auVar120;
  lift_vreg auVar119;
  lift_vreg auVar126;
  lift_vreg auVar125;
  lift_vreg auVar124;
  lift_vreg auVar123;
  lift_vreg auVar130;
  lift_vreg auVar129;
  lift_vreg auVar128;
  lift_vreg auVar127;
  float fVar131;
  lift_vreg auVar132;
  lift_vreg auVar133;
  lift_vreg auVar137;
  lift_vreg auVar136;
  lift_vreg auVar135;
  lift_vreg auVar134;
  lift_vreg auVar141;
  lift_vreg auVar140;
  lift_vreg auVar139;
  lift_vreg auVar138;
  lift_vreg auVar145;
  lift_vreg auVar144;
  lift_vreg auVar143;
  lift_vreg auVar142;
  lift_vreg auVar149;
  lift_vreg auVar148;
  lift_vreg auVar147;
  lift_vreg auVar146;
  float fVar150;
  float fVar162;
  lift_vreg auVar151;
  lift_vreg auVar152;
  lift_vreg auVar153;
  lift_vreg auVar157;
  lift_vreg auVar156;
  lift_vreg auVar155;
  lift_vreg auVar154;
  lift_vreg auVar161;
  lift_vreg auVar160;
  lift_vreg auVar159;
  lift_vreg auVar158;
  float fVar163;
  ulong uVar164;
  lift_vreg auVar165;
  lift_vreg auVar166;
  float fVar172;
  lift_vreg auVar167;
  lift_vreg auVar171;
  lift_vreg auVar170;
  lift_vreg auVar169;
  lift_vreg auVar168;
  lift_vreg auVar173;
  lift_vreg auVar174;
  lift_vreg auVar175;
  lift_vreg auVar176;
  lift_vreg auVar180;
  lift_vreg auVar179;
  lift_vreg auVar178;
  lift_vreg auVar177;
  lift_vreg auVar184;
  lift_vreg auVar183;
  lift_vreg auVar182;
  lift_vreg auVar181;
  ulong uVar185;
  lift_vreg auVar186;
  lift_vreg auVar187;
  lift_vreg auVar188;
  lift_vreg auVar192;
  lift_vreg auVar191;
  lift_vreg auVar190;
  lift_vreg auVar189;
  lift_vreg auVar196;
  lift_vreg auVar195;
  lift_vreg auVar194;
  lift_vreg auVar193;
  lift_vreg auVar200;
  lift_vreg auVar199;
  lift_vreg auVar198;
  lift_vreg auVar197;
  float fVar203;
  lift_vreg auVar201;
  lift_vreg auVar202;
  float fVar204;
  float fVar207;
  lift_vreg auVar205;
  lift_vreg auVar206;
  float fVar208;
  float fVar212;
  lift_vreg auVar209;
  lift_vreg auVar210;
  lift_vreg auVar211;
  lift_vreg auVar213;
  lift_vreg auVar214;
  lift_vreg auVar215;
  lift_vreg auVar216;
  double dVar217;
  lift_vreg auVar218;
  lift_vreg auVar219;
  double dVar220;
  float fVar221;
  float fVar224;
  lift_vreg auVar222;
  lift_vreg auVar223;
  lift_vreg auVar225;
  lift_vreg auVar226;
  double dVar227;
  lift_vreg auVar228;
  lift_vreg auVar229;
  lift_vreg auVar230;
  lift_vreg auVar231;
  float fVar232;
  float fVar236;
  lift_vreg auVar233;
  lift_vreg auVar234;
  lift_vreg auVar235;
  float fVar237;
  float fVar240;
  lift_vreg auVar238;
  lift_vreg auVar239;
  double dVar241;
  float fVar244;
  lift_vreg auVar242;
  lift_vreg auVar243;
  lift_vreg auVar245;
  lift_vreg auVar246;
  float fVar247;
  double dVar248;
  float fVar252;
  lift_vreg auVar249;
  double dVar253;
  lift_vreg auVar250;
  lift_vreg auVar251;
  double dVar254;
  lift_vreg auVar255;
  lift_vreg auVar256;
  double dVar257;
  double dVar258;
  lift_vreg auVar259;
  double dVar260;
  double dVar261;
  lift_vreg auVar262;
  double dVar263;
  double dVar264;
  double dVar265;
  float fVar266;
  ulong uVar267;
  double dVar268;
  float fVar271;
  lift_vreg auVar269;
  lift_vreg auVar270;
  double dVar272;
  double dVar273;
  lift_vreg auVar274;
  lift_vreg auVar275;
  double dVar276;
  double dVar277;
  
  puVar84 = (undefined8 *)param_1[0x4f];
  lVar83 = param_1[0x26];
  if (0 < (int)param_1[7]) {
    auVar262 = NEON_fmov_v(0x3fc0000000000000,8);
    piVar86 = (int *)(puVar84 + 0xb);
    puVar89 = (undefined *)0x0;
    iVar85 = 0;
    iVar87 = 0;
    do {
      puVar84 = (undefined8 *)(puVar84 + 1);
      iVar88 = *(int *)(lVar83 + 0x28) + *(int *)(lVar83 + 0x24) * 0x100;
      dVar261 = LIFT_LANE(auVar262, 0, 8);
      dVar263 = LIFT_LANE(auVar262, 8, 8);
      if (iVar88 == 0x707) {
        iVar88 = 0;
        puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_7x7_00bc0258, 0, 8);
      }
      else if (iVar88 < 0x708) {
        if (iVar88 == 0x402) {
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_4x2_00bc4048, 0, 8);
          iVar88 = 0;
        }
        else if (iVar88 < 0x403) {
          if (iVar88 == 0x202) {
            puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_2x2_00bc0cf8, 0, 8);
            iVar88 = 0;
          }
          else if (iVar88 < 0x203) {
            if (iVar88 == 0x102) {
              puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_1x2_00bc1460, 0, 8);
              iVar88 = 0;
            }
            else if (iVar88 == 0x201) {
              puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_2x1_00bc0090, 0, 8);
              iVar88 = 0;
            }
            else {
              if (iVar88 != 0x101) goto LAB_0099e52c;
              puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_1x1_00bc2168, 0, 8);
              iVar88 = 0;
            }
          }
          else if (iVar88 == 0x303) {
            puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_3x3_00bc3228, 0, 8);
            iVar88 = 0;
          }
          else if (iVar88 == 0x306) {
            puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_3x6_00bc3d88, 0, 8);
            iVar88 = 0;
          }
          else {
            if (iVar88 != 0x204) goto LAB_0099e52c;
            puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_2x4_00bc2600, 0, 8);
            iVar88 = 0;
          }
        }
        else if (iVar88 == 0x50a) {
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_5x10_00bc4f50, 0, 8);
          iVar88 = 0;
        }
        else if (iVar88 < 0x50b) {
          if (iVar88 == 0x408) {
            puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_4x8_00bc5900, 0, 8);
            iVar88 = 0;
          }
          else if (iVar88 == 0x505) {
            puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_5x5_00bc1a68, 0, 8);
            iVar88 = 0;
          }
          else {
            if (iVar88 != 0x404) goto LAB_0099e52c;
            puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_4x4_00bc2748, 0, 8);
            iVar88 = 0;
          }
        }
        else if (iVar88 == 0x606) {
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_6x6_00bc4080, 0, 8);
          iVar88 = 0;
        }
        else if (iVar88 == 0x60c) {
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_6x12_00bc1ee8, 0, 8);
          iVar88 = 0;
        }
        else {
          if (iVar88 != 0x603) goto LAB_0099e52c;
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_6x3_00bc1c40, 0, 8);
          iVar88 = 0;
        }
      }
      else if (iVar88 == 0xb0b) {
        iVar88 = 0;
        puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_11x11_00bbfd50, 0, 8);
      }
      else if (iVar88 < 0xb0c) {
        if (iVar88 == 0x810) {
          iVar88 = 0;
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_8x16_00bc2200, 0, 8);
        }
        else if (iVar88 < 0x811) {
          if (iVar88 == 0x804) {
            iVar88 = 0;
            puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_8x4_00bc2a20, 0, 8);
          }
          else if (iVar88 == 0x808) {
            iVar88 = (int)param_1[0xc];
            if (iVar88 == 1) {
              puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_ifast_00bc2d28, 0, 8);
            }
            else if (iVar88 == 0) {
              iVar88 = 0;
              puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_islow_00bc21f0, 0, 8);
            }
            else if (iVar88 == 2) {
              puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_float_00bc1c68, 0, 8);
            }
            else {
              puVar73 = (undefined8 *)*param_1;
              *(undefined4 *)(puVar73 + 5) = 0x31;
              lift_fcall((unsigned long)(*puVar73), param_1);
              iVar88 = iVar87;
            }
          }
          else {
            if (iVar88 != 0x70e) goto LAB_0099e52c;
            puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_7x14_00bc30d8, 0, 8);
            iVar88 = 0;
          }
        }
        else if (iVar88 == 0xa05) {
          iVar88 = 0;
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_10x5_00bc29c0, 0, 8);
        }
        else if (iVar88 == 0xa0a) {
          iVar88 = 0;
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_10x10_00bc3608, 0, 8);
        }
        else {
          if (iVar88 != 0x909) goto LAB_0099e52c;
          iVar88 = 0;
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_9x9_00bc4dd8, 0, 8);
        }
      }
      else if (iVar88 == 0xe07) {
        puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_14x7_00bc4428, 0, 8);
        iVar88 = 0;
      }
      else if (iVar88 < 0xe08) {
        if (iVar88 == 0xc0c) {
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_12x12_00bc4bf0, 0, 8);
          iVar88 = 0;
        }
        else if (iVar88 == 0xd0d) {
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_13x13_00bc5608, 0, 8);
          iVar88 = 0;
        }
        else {
          if (iVar88 != 0xc06) goto LAB_0099e52c;
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_12x6_00bc1ed0, 0, 8);
          iVar88 = 0;
        }
      }
      else if (iVar88 == 0xf0f) {
        puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_15x15_00bc1520, 0, 8);
        iVar88 = 0;
      }
      else if (iVar88 < 0xf10) {
        if (iVar88 == 0xe0e) {
          puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_14x14_00bc0650, 0, 8);
          iVar88 = 0;
        }
        else {
LAB_0099e52c:
          lVar75 = *param_1;
          *(int *)(lVar75 + 0x2c) = *(int *)(lVar83 + 0x24);
          *(undefined4 *)(lVar75 + 0x28) = 7;
          *(undefined4 *)(*param_1 + 0x30) = *(undefined4 *)(lVar83 + 0x28);
          lift_icall((void *)(*param_1), param_1);
          iVar88 = iVar87;
        }
      }
      else if (iVar88 == 0x1008) {
        puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_16x8_00bc05a8, 0, 8);
        iVar88 = 0;
      }
      else {
        if (iVar88 != 0x1010) goto LAB_0099e52c;
        puVar89 = (decltype(puVar89))lift_load(&PTR_jpeg_idct_16x16_00bc1d28, 0, 8);
        iVar88 = 0;
      }
      iVar87 = *(int *)(lVar83 + 0x34);
      *puVar84 = (undefined8)(puVar89);
      if (((iVar87 != 0) && (*piVar86 != iVar88)) &&
         (pauVar76 = *(undefined1 (**) [12])(lVar83 + 0x50), pauVar76 != (undefined1 (*) [12])0x0))
      {
        *piVar86 = iVar88;
        if (iVar88 == 1) {
          lVar80 = *(long *)(lVar83 + 0x58);
          lVar75 = 0;
          do {
            *(int *)(lVar80 + lVar75 * 4) =
                 (int)((long)(int)(uint)*(ushort *)(*pauVar76 + lVar75 * 2) *
                       (long)(int)((const short *)&DAT_00a6ae50)[lVar75] + 0x800 >> 0xc);
            lVar75 = lVar75 + 1;
          } while (lVar75 != 0x40);
        }
        else if (iVar88 == 2) {
          auVar24 = *pauVar76;
          auVar23 = *pauVar76;
          uVar115 = (decltype(uVar115))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[1] + 4),(uint)(ulong)LIFT_LANE(auVar23, 0, 2)));
          LIFT_LANE(auVar25, 8, 2) = *(undefined2 *)(pauVar76[2] + 8);
          LIFT_LANE(auVar25, 0, 8) = uVar115;
          LIFT_LANE(auVar25, 10, 2) = 0;
          LIFT_LANE(auVar25, 12, 2) = *(undefined2 *)pauVar76[4];
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[1] + 10),(uint)(ulong)LIFT_LANE(auVar24, 6, 2)));
          LIFT_LANE(auVar26, 8, 2) = *(undefined2 *)(pauVar76[3] + 2);
          LIFT_LANE(auVar26, 0, 8) = uVar74;
          LIFT_LANE(auVar26, 10, 2) = 0;
          LIFT_LANE(auVar26, 12, 2) = *(undefined2 *)(pauVar76[4] + 6);
          uVar106 = (decltype(uVar106))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[1] + 6),(uint)(ulong)LIFT_LANE(auVar24, 2, 2)));
          LIFT_LANE(auVar27, 8, 2) = *(undefined2 *)(pauVar76[2] + 10);
          LIFT_LANE(auVar27, 0, 8) = uVar106;
          LIFT_LANE(auVar27, 10, 2) = 0;
          LIFT_LANE(auVar27, 12, 2) = *(undefined2 *)(pauVar76[4] + 2);
          LIFT_LANE(auVar173, 0, 8) = (ulong)lift_vreg_read_part(auVar25, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar173, 8, 2) = *(undefined2 *)pauVar76[4];
          lift_vreg_write_part(auVar173, 10, 6, 0);
          LIFT_LANE(auVar201, 0, 8) = uVar74 & 0xffffffff;
          LIFT_LANE(auVar201, 8, 2) = *(undefined2 *)(pauVar76[1] + 10);
          lift_vreg_write_part(auVar201, 10, 6, 0);
          uVar185 = (decltype(uVar185))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[2] + 2),(uint)(ulong)LIFT_LANE(auVar24, 10, 2)));
          LIFT_LANE(auVar28, 8, 2) = *(undefined2 *)(pauVar76[3] + 6);
          LIFT_LANE(auVar28, 0, 8) = uVar185;
          LIFT_LANE(auVar28, 10, 2) = 0;
          LIFT_LANE(auVar28, 12, 2) = *(undefined2 *)(pauVar76[4] + 10);
          LIFT_LANE(auVar233, 0, 8) = uVar106 & 0xffffffff;
          LIFT_LANE(auVar233, 8, 2) = *(undefined2 *)(pauVar76[1] + 6);
          lift_vreg_write_part(auVar233, 10, 6, 0);
          puVar73 = (undefined8 *)(*(undefined8 **)(lVar83 + 0x58));
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[2] + 6),
                                       (uint)(ushort)((ulong)*(undefined8 *)(*pauVar76 + 8) >> 0x30)
                                      ));
          LIFT_LANE(auVar29, 8, 2) = *(undefined2 *)(pauVar76[3] + 10);
          LIFT_LANE(auVar29, 0, 8) = uVar74;
          LIFT_LANE(auVar29, 10, 2) = 0;
          LIFT_LANE(auVar29, 12, 2) = *(undefined2 *)(pauVar76[5] + 2);
          auVar202 = NEON_scvtf(auVar201,8);
          uVar267 = (decltype(uVar267))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[1] + 8),(uint)(ulong)LIFT_LANE(auVar23, 4, 2)));
          LIFT_LANE(auVar30, 8, 2) = *(undefined2 *)pauVar76[3];
          LIFT_LANE(auVar30, 0, 8) = uVar267;
          LIFT_LANE(auVar30, 10, 2) = 0;
          LIFT_LANE(auVar30, 12, 2) = *(undefined2 *)(pauVar76[4] + 4);
          uVar106 = (decltype(uVar106))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[2] + 4),
                                        (uint)(ushort)((ulong)*(undefined8 *)(*pauVar76 + 8) >> 0x20
                                                      )));
          LIFT_LANE(auVar31, 8, 2) = *(undefined2 *)(pauVar76[3] + 8);
          LIFT_LANE(auVar31, 0, 8) = uVar106;
          LIFT_LANE(auVar31, 10, 2) = 0;
          LIFT_LANE(auVar31, 12, 2) = *(undefined2 *)pauVar76[5];
          auVar209 = NEON_scvtf(auVar233,8);
          uVar164 = (decltype(uVar164))CONCAT26(0,CONCAT24(*(undefined2 *)pauVar76[2],(uint)(ulong)LIFT_LANE(auVar23, 8, 2)));
          LIFT_LANE(auVar32, 8, 2) = *(undefined2 *)(pauVar76[3] + 4);
          LIFT_LANE(auVar32, 0, 8) = uVar164;
          LIFT_LANE(auVar32, 10, 2) = 0;
          LIFT_LANE(auVar32, 12, 2) = *(undefined2 *)(pauVar76[4] + 8);
          LIFT_LANE(auVar116, 0, 8) = uVar115 & 0xffffffff;
          LIFT_LANE(auVar116, 8, 2) = *(undefined2 *)(pauVar76[1] + 4);
          lift_vreg_write_part(auVar116, 10, 6, 0);
          auVar249 = NEON_scvtf(auVar173,8);
          LIFT_LANE(auVar223, 0, 8) = (ulong)lift_vreg_read_part(auVar26, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar223, 8, 2) = *(undefined2 *)(pauVar76[4] + 6);
          lift_vreg_write_part(auVar223, 10, 6, 0);
          LIFT_LANE(auVar242, 0, 8) = uVar185 & 0xffffffff;
          LIFT_LANE(auVar242, 8, 2) = *(undefined2 *)(pauVar76[2] + 2);
          lift_vreg_write_part(auVar242, 10, 6, 0);
          auVar117 = NEON_scvtf(auVar116,8);
          LIFT_LANE(auVar205, 0, 8) = uVar267 & 0xffffffff;
          LIFT_LANE(auVar205, 8, 2) = *(undefined2 *)(pauVar76[1] + 8);
          lift_vreg_write_part(auVar205, 10, 6, 0);
          auVar111 = NEON_scvtf(auVar223,8);
          LIFT_LANE(auVar238, 0, 8) = uVar106 & 0xffffffff;
          LIFT_LANE(auVar238, 8, 2) = *(undefined2 *)(pauVar76[2] + 4);
          lift_vreg_write_part(auVar238, 10, 6, 0);
          LIFT_LANE(auVar234, 0, 8) = uVar74 & 0xffffffff;
          LIFT_LANE(auVar234, 8, 2) = *(undefined2 *)(pauVar76[2] + 6);
          lift_vreg_write_part(auVar234, 10, 6, 0);
          auVar243 = NEON_scvtf(auVar242,8);
          LIFT_LANE(auVar210, 0, 8) = uVar164 & 0xffffffff;
          LIFT_LANE(auVar210, 8, 2) = *(undefined2 *)pauVar76[2];
          lift_vreg_write_part(auVar210, 10, 6, 0);
          auVar206 = NEON_scvtf(auVar205,8);
          auVar239 = NEON_scvtf(auVar238,8);
          auVar235 = NEON_scvtf(auVar234,8);
          auVar211 = NEON_scvtf(auVar210,8);
          LIFT_LANE(auVar228, 0, 8) = (ulong)lift_vreg_read_part(auVar31, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar228, 8, 2) = *(undefined2 *)pauVar76[5];
          lift_vreg_write_part(auVar228, 10, 6, 0);
          dVar241 = _DAT_00a6aed0 * LIFT_LANE(auVar243, 0, 8) * _DAT_0099f320;
          uVar106 = (decltype(uVar106))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[6] + 8),
                                        (uint)*(ushort *)(pauVar76[5] + 4)));
          LIFT_LANE(auVar33, 8, 2) = *(undefined2 *)pauVar76[8];
          LIFT_LANE(auVar33, 0, 8) = uVar106;
          LIFT_LANE(auVar33, 10, 2) = 0;
          LIFT_LANE(auVar33, 12, 2) = *(undefined2 *)(pauVar76[9] + 4);
          auVar229 = NEON_scvtf(auVar228,8);
          uVar164 = (decltype(uVar164))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[7] + 4),
                                        (uint)*(ushort *)pauVar76[6]));
          LIFT_LANE(auVar34, 8, 2) = *(undefined2 *)(pauVar76[8] + 8);
          LIFT_LANE(auVar34, 0, 8) = uVar164;
          LIFT_LANE(auVar34, 10, 2) = 0;
          LIFT_LANE(auVar34, 12, 2) = *(undefined2 *)pauVar76[10];
          LIFT_LANE(auVar226, 0, 8) = (ulong)lift_vreg_read_part(auVar29, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar226, 8, 2) = *(undefined2 *)(pauVar76[5] + 2);
          lift_vreg_write_part(auVar226, 10, 6, 0);
          LIFT_LANE(auVar274, 0, 8) = (ulong)lift_vreg_read_part(auVar27, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar274, 8, 2) = *(undefined2 *)(pauVar76[4] + 2);
          lift_vreg_write_part(auVar274, 10, 6, 0);
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[7] + 10),
                                       (uint)*(ushort *)(pauVar76[6] + 6)));
          LIFT_LANE(auVar35, 8, 2) = *(undefined2 *)(pauVar76[9] + 2);
          LIFT_LANE(auVar35, 0, 8) = uVar74;
          LIFT_LANE(auVar35, 10, 2) = 0;
          LIFT_LANE(auVar35, 12, 2) = *(undefined2 *)(pauVar76[10] + 6);
          auVar107 = NEON_scvtf(auVar226,8);
          LIFT_LANE(auVar269, 0, 8) = (ulong)lift_vreg_read_part(auVar30, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar269, 8, 2) = *(undefined2 *)(pauVar76[4] + 4);
          lift_vreg_write_part(auVar269, 10, 6, 0);
          auVar275 = NEON_scvtf(auVar274,8);
          LIFT_LANE(auVar222, 0, 8) = uVar74 & 0xffffffff;
          LIFT_LANE(auVar222, 8, 2) = *(undefined2 *)(pauVar76[7] + 10);
          lift_vreg_write_part(auVar222, 10, 6, 0);
          auVar270 = NEON_scvtf(auVar269,8);
          dVar272 = _DAT_00a6aee0 * LIFT_LANE(auVar275, 0, 8) * _DAT_0099f2f0;
          dVar276 = _UNK_00a6aee8 * LIFT_LANE(auVar275, 8, 8) * _UNK_0099f2f8;
          auVar223 = NEON_scvtf(auVar222,8);
          dVar268 = _DAT_00a6aee0 * LIFT_LANE(auVar270, 0, 8) * _DAT_0099f300;
          LIFT_LANE(auVar255, 0, 8) = (ulong)lift_vreg_read_part(auVar32, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar255, 8, 2) = *(undefined2 *)(pauVar76[4] + 8);
          lift_vreg_write_part(auVar255, 10, 6, 0);
          dVar248 = _DAT_00a6aee0 * LIFT_LANE(auVar111, 0, 8) * _DAT_0099f310;
          dVar253 = _UNK_00a6aee8 * LIFT_LANE(auVar111, 8, 8) * _UNK_0099f318;
          LIFT_LANE(auVar259, 0, 8) = (ulong)lift_vreg_read_part(auVar28, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar259, 8, 2) = *(undefined2 *)(pauVar76[4] + 10);
          lift_vreg_write_part(auVar259, 10, 6, 0);
          auVar256 = NEON_scvtf(auVar255,8);
          auVar111 = NEON_scvtf(auVar259,8);
          dVar8 = _DAT_00a6aee0 * LIFT_LANE(auVar256, 0, 8);
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[6] + 10),
                                       (uint)*(ushort *)(pauVar76[5] + 6)));
          LIFT_LANE(auVar36, 8, 2) = *(undefined2 *)(pauVar76[8] + 2);
          LIFT_LANE(auVar36, 0, 8) = uVar74;
          LIFT_LANE(auVar36, 10, 2) = 0;
          LIFT_LANE(auVar36, 12, 2) = *(undefined2 *)(pauVar76[9] + 6);
          dVar258 = _DAT_00a6aee0 * LIFT_LANE(auVar111, 0, 8) * _DAT_0099f320;
          dVar260 = _UNK_00a6aee8 * LIFT_LANE(auVar111, 8, 8) * _UNK_0099f328;
          LIFT_LANE(auVar231, 0, 8) = uVar74 & 0xffffffff;
          LIFT_LANE(auVar231, 8, 2) = *(undefined2 *)(pauVar76[6] + 10);
          lift_vreg_write_part(auVar231, 10, 6, 0);
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(*(undefined2 *)pauVar76[7],(uint)*(ushort *)(pauVar76[5] + 8)
                                      ));
          LIFT_LANE(auVar37, 8, 2) = *(undefined2 *)(pauVar76[8] + 4);
          LIFT_LANE(auVar37, 0, 8) = uVar74;
          LIFT_LANE(auVar37, 10, 2) = 0;
          LIFT_LANE(auVar37, 12, 2) = *(undefined2 *)(pauVar76[9] + 8);
          LIFT_LANE(auVar218, 0, 8) = (ulong)lift_vreg_read_part(auVar36, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar218, 8, 2) = *(undefined2 *)(pauVar76[9] + 6);
          lift_vreg_write_part(auVar218, 10, 6, 0);
          dVar7 = _DAT_00a6aee0 * LIFT_LANE(auVar229, 0, 8) * _DAT_0099f330;
          auVar112 = NEON_scvtf(auVar231,8);
          auVar219 = NEON_scvtf(auVar218,8);
          LIFT_LANE(auVar186, 0, 8) = uVar74 & 0xffffffff;
          LIFT_LANE(auVar186, 8, 2) = *(undefined2 *)pauVar76[7];
          lift_vreg_write_part(auVar186, 10, 6, 0);
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[7] + 2),
                                       (uint)*(ushort *)(pauVar76[5] + 10)));
          LIFT_LANE(auVar38, 8, 2) = *(undefined2 *)(pauVar76[8] + 6);
          LIFT_LANE(auVar38, 0, 8) = uVar74;
          LIFT_LANE(auVar38, 10, 2) = 0;
          LIFT_LANE(auVar38, 12, 2) = *(undefined2 *)(pauVar76[9] + 10);
          LIFT_LANE(auVar215, 0, 8) = (ulong)lift_vreg_read_part(auVar37, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar215, 8, 2) = *(undefined2 *)(pauVar76[9] + 8);
          lift_vreg_write_part(auVar215, 10, 6, 0);
          dVar110 = _DAT_00a6aef0 * LIFT_LANE(auVar112, 0, 8) * _DAT_0099f2f0;
          auVar187 = NEON_scvtf(auVar186,8);
          LIFT_LANE(auVar174, 0, 8) = uVar74 & 0xffffffff;
          LIFT_LANE(auVar174, 8, 2) = *(undefined2 *)(pauVar76[7] + 2);
          lift_vreg_write_part(auVar174, 10, 6, 0);
          auVar216 = NEON_scvtf(auVar215,8);
          uVar115 = (decltype(uVar115))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[7] + 6),
                                        (uint)*(ushort *)(pauVar76[6] + 2)));
          LIFT_LANE(auVar39, 8, 2) = *(undefined2 *)(pauVar76[8] + 10);
          LIFT_LANE(auVar39, 0, 8) = uVar115;
          LIFT_LANE(auVar39, 10, 2) = 0;
          LIFT_LANE(auVar39, 12, 2) = *(undefined2 *)(pauVar76[10] + 2);
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(*(undefined2 *)(pauVar76[7] + 8),
                                       (uint)*(ushort *)(pauVar76[6] + 4)));
          LIFT_LANE(auVar40, 8, 2) = *(undefined2 *)pauVar76[9];
          LIFT_LANE(auVar40, 0, 8) = uVar74;
          LIFT_LANE(auVar40, 10, 2) = 0;
          LIFT_LANE(auVar40, 12, 2) = *(undefined2 *)(pauVar76[10] + 4);
          auVar175 = NEON_scvtf(auVar174,8);
          dVar254 = _DAT_00a6aee0 * LIFT_LANE(auVar107, 0, 8) * _DAT_0099f340;
          dVar257 = _UNK_00a6aee8 * LIFT_LANE(auVar107, 8, 8) * _UNK_0099f348;
          LIFT_LANE(auVar230, 0, 8) = uVar115 & 0xffffffff;
          LIFT_LANE(auVar230, 8, 2) = *(undefined2 *)(pauVar76[7] + 6);
          lift_vreg_write_part(auVar230, 10, 6, 0);
          LIFT_LANE(auVar225, 0, 8) = uVar74 & 0xffffffff;
          LIFT_LANE(auVar225, 8, 2) = *(undefined2 *)(pauVar76[7] + 8);
          lift_vreg_write_part(auVar225, 10, 6, 0);
          LIFT_LANE(auVar246, 0, 8) = uVar106 & 0xffffffff;
          LIFT_LANE(auVar246, 8, 2) = *(undefined2 *)(pauVar76[6] + 8);
          lift_vreg_write_part(auVar246, 10, 6, 0);
          LIFT_LANE(auVar250, 0, 8) = uVar164 & 0xffffffff;
          LIFT_LANE(auVar250, 8, 2) = *(undefined2 *)(pauVar76[7] + 4);
          lift_vreg_write_part(auVar250, 10, 6, 0);
          LIFT_LANE(auVar213, 0, 8) = (ulong)lift_vreg_read_part(auVar38, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar213, 8, 2) = *(undefined2 *)(pauVar76[9] + 10);
          lift_vreg_write_part(auVar213, 10, 6, 0);
          auVar231 = NEON_scvtf(auVar230,8);
          auVar226 = NEON_scvtf(auVar225,8);
          auVar111 = NEON_scvtf(auVar246,8);
          auVar251 = NEON_scvtf(auVar250,8);
          auVar214 = NEON_scvtf(auVar213,8);
          LIFT_LANE(auVar165, 0, 8) = (ulong)lift_vreg_read_part(auVar39, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar165, 8, 2) = *(undefined2 *)(pauVar76[10] + 2);
          lift_vreg_write_part(auVar165, 10, 6, 0);
          LIFT_LANE(auVar151, 0, 8) = (ulong)lift_vreg_read_part(auVar40, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar151, 8, 2) = *(undefined2 *)(pauVar76[10] + 4);
          lift_vreg_write_part(auVar151, 10, 6, 0);
          LIFT_LANE(auVar275, 0, 8) = (ulong)lift_vreg_read_part(auVar35, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar275, 8, 2) = *(undefined2 *)(pauVar76[10] + 6);
          lift_vreg_write_part(auVar275, 10, 6, 0);
          auVar166 = NEON_scvtf(auVar165,8);
          dVar227 = _DAT_00a6aef0 * LIFT_LANE(auVar231, 0, 8) * _DAT_0099f320;
          auVar152 = NEON_scvtf(auVar151,8);
          auVar275 = NEON_scvtf(auVar275,8);
          LIFT_LANE(auVar118, 0, 4) = (float)(LIFT_LANE(auVar117, 0, 8) * _DAT_00a6aed0 * dVar261);
          LIFT_LANE(auVar118, 4, 4) = (float)(LIFT_LANE(auVar117, 8, 8) * _UNK_00a6aed8 * dVar263);
          fVar232 = (float)(_DAT_00a6aed0 * LIFT_LANE(auVar235, 0, 8) * _DAT_0099f340 * dVar261);
          fVar236 = (float)(_UNK_00a6aed8 * LIFT_LANE(auVar235, 8, 8) * _UNK_0099f348 * dVar263);
          LIFT_LANE(auVar245, 0, 8) = (ulong)lift_vreg_read_part(auVar33, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar245, 8, 2) = *(undefined2 *)(pauVar76[9] + 4);
          lift_vreg_write_part(auVar245, 10, 6, 0);
          LIFT_LANE(auVar132, 0, 8) = (ulong)lift_vreg_read_part(auVar34, 8, 6) & 0xffffffff;
          LIFT_LANE(auVar132, 8, 2) = *(undefined2 *)pauVar76[10];
          lift_vreg_write_part(auVar132, 10, 6, 0);
          auVar246 = NEON_scvtf(auVar245,8);
          auVar117 = NEON_scvtf(auVar132,8);
          fVar203 = (float)(_UNK_00a6aed8 * LIFT_LANE(auVar202, 8, 8) * _UNK_0099f318 * dVar263);
          fVar208 = (float)(_DAT_00a6aed0 * LIFT_LANE(auVar211, 0, 8) * dVar261);
          fVar212 = (float)(_UNK_00a6aed8 * LIFT_LANE(auVar211, 8, 8) * dVar263);
          dVar5 = _DAT_00a6aed0 * LIFT_LANE(auVar209, 0, 8) * _DAT_0099f2f0 * dVar261;
          dVar103 = _UNK_00a6aed8 * LIFT_LANE(auVar209, 8, 8) * _UNK_0099f2f8 * dVar263;
          fVar95 = (float)(_UNK_00a6aee8 * LIFT_LANE(auVar256, 8, 8) * dVar263);
          LIFT_LANE(auVar107, 8, 4) = SUB84(dVar103,0);
          LIFT_LANE(auVar107, 0, 8) = dVar5;
          LIFT_LANE(auVar107, 12, 4) = (int)((ulong)dVar103 >> 0x20);
          fVar131 = (float)LIFT_LANE(auVar107, 8, 8);
          dVar103 = _DAT_00a6aef0 * LIFT_LANE(auVar223, 0, 8) * _DAT_0099f340 * dVar261;
          dVar105 = _UNK_00a6aef8 * LIFT_LANE(auVar223, 8, 8) * _UNK_0099f348 * dVar263;
          LIFT_LANE(auVar133, 0, 8) = _DAT_00a6af00 * LIFT_LANE(auVar117, 0, 8);
          LIFT_LANE(auVar133, 8, 8) = _UNK_00a6af08 * LIFT_LANE(auVar117, 8, 8);
          fVar90 = (float)(LIFT_LANE(auVar249, 0, 8) * _DAT_00a6aee0 * dVar261);
          fVar96 = (float)(LIFT_LANE(auVar249, 8, 8) * _UNK_00a6aee8 * dVar263);
          LIFT_LANE(auVar118, 12, 4) = fVar96;
          LIFT_LANE(auVar118, 8, 4) = fVar90;
          fVar204 = (float)(_DAT_00a6aed0 * LIFT_LANE(auVar206, 0, 8) * _DAT_0099f300 * dVar261);
          fVar207 = (float)(_UNK_00a6aed8 * LIFT_LANE(auVar206, 8, 8) * _UNK_0099f308 * dVar263);
          fVar244 = (float)(_UNK_00a6aed8 * LIFT_LANE(auVar243, 8, 8) * _UNK_0099f328 * dVar263);
          fVar237 = (float)(_DAT_00a6aed0 * LIFT_LANE(auVar239, 0, 8) * _DAT_0099f330 * dVar261);
          fVar240 = (float)(_UNK_00a6aed8 * LIFT_LANE(auVar239, 8, 8) * _UNK_0099f338 * dVar263);
          dVar217 = _DAT_00a6af00 * LIFT_LANE(auVar219, 0, 8) * _DAT_0099f2f0;
          dVar220 = _UNK_00a6af08 * LIFT_LANE(auVar219, 8, 8) * _UNK_0099f2f8;
          fVar97 = (float)(_UNK_00a6aee8 * LIFT_LANE(auVar270, 8, 8) * _UNK_0099f308 * dVar263);
          fVar98 = (float)(_UNK_00a6aee8 * LIFT_LANE(auVar229, 8, 8) * _UNK_0099f338 * dVar263);
          fVar247 = (float)(_DAT_00a6aef0 * LIFT_LANE(auVar251, 0, 8) * dVar261);
          fVar252 = (float)(_UNK_00a6aef8 * LIFT_LANE(auVar251, 8, 8) * dVar263);
          dVar264 = _DAT_00a6af00 * LIFT_LANE(auVar166, 0, 8) * _DAT_0099f320;
          dVar265 = _UNK_00a6af08 * LIFT_LANE(auVar166, 8, 8) * _UNK_0099f328;
          fVar163 = (float)(_DAT_00a6aef0 * LIFT_LANE(auVar187, 0, 8) * _DAT_0099f300 * dVar261);
          fVar172 = (float)(_UNK_00a6aef8 * LIFT_LANE(auVar187, 8, 8) * _UNK_0099f308 * dVar263);
          LIFT_LANE(auVar176, 4, 4) = fVar172;
          LIFT_LANE(auVar176, 0, 4) = fVar163;
          LIFT_LANE(auVar188, 0, 8) = _DAT_00a6af00 * LIFT_LANE(auVar214, 0, 8) * _DAT_0099f310 * dVar261;
          LIFT_LANE(auVar188, 8, 8) = _UNK_00a6af08 * LIFT_LANE(auVar214, 8, 8) * _UNK_0099f318 * dVar263;
          fVar150 = (float)(LIFT_LANE(auVar111, 0, 8) * _DAT_00a6aef0 * dVar261);
          fVar162 = (float)(LIFT_LANE(auVar111, 8, 8) * _UNK_00a6aef8 * dVar263);
          LIFT_LANE(auVar117, 4, 4) = fVar162;
          LIFT_LANE(auVar117, 0, 4) = fVar150;
          fVar108 = (float)(_UNK_00a6aef8 * LIFT_LANE(auVar112, 8, 8) * _UNK_0099f2f8 * dVar263);
          LIFT_LANE(auVar111, 8, 4) = SUB84(dVar105,0);
          LIFT_LANE(auVar111, 0, 8) = dVar103;
          LIFT_LANE(auVar111, 12, 4) = (int)((ulong)dVar105 >> 0x20);
          fVar109 = (float)dVar103;
          fVar114 = (float)LIFT_LANE(auVar111, 8, 8);
          fVar91 = (float)(LIFT_LANE(auVar133, 0, 8) * dVar261);
          fVar99 = (float)(LIFT_LANE(auVar133, 8, 8) * dVar263);
          dVar273 = _DAT_00a6af00 * LIFT_LANE(auVar275, 0, 8) * _DAT_0099f340;
          dVar277 = _UNK_00a6af08 * LIFT_LANE(auVar275, 8, 8) * _UNK_0099f348;
          fVar104 = (float)(_UNK_00a6aef8 * LIFT_LANE(auVar231, 8, 8) * _UNK_0099f328 * dVar263);
          fVar221 = (float)(_DAT_00a6aef0 * LIFT_LANE(auVar175, 0, 8) * _DAT_0099f310 * dVar261);
          fVar224 = (float)(_UNK_00a6aef8 * LIFT_LANE(auVar175, 8, 8) * _UNK_0099f318 * dVar263);
          fVar266 = (float)(_DAT_00a6aef0 * LIFT_LANE(auVar226, 0, 8) * _DAT_0099f330 * dVar261);
          fVar271 = (float)(_UNK_00a6aef8 * LIFT_LANE(auVar226, 8, 8) * _UNK_0099f338 * dVar263);
          lift_vreg_write_part(auVar134, 4, 12, lift_vreg_read_part(auVar133, 4, 12));
          LIFT_LANE(auVar134, 0, 4) = LIFT_LANE(auVar118, 0, 4);
          LIFT_LANE(auVar136, 12, 4) = (undefined4)((ulong)LIFT_LANE(auVar133, 8, 8) >> 0x20);
          LIFT_LANE(auVar136, 0, 8) = LIFT_LANE(auVar134, 0, 8);
          LIFT_LANE(auVar136, 8, 4) = fVar208;
          LIFT_LANE(auVar135, 8, 8) = LIFT_LANE(auVar136, 8, 8);
          LIFT_LANE(auVar135, 4, 4) = fVar204;
          LIFT_LANE(auVar135, 0, 4) = LIFT_LANE(auVar118, 0, 4);
          lift_vreg_write_part(auVar137, 0, 12, lift_vreg_read_part(auVar135, 0, 12));
          LIFT_LANE(auVar137, 12, 4) = fVar237;
          dVar103 = _DAT_00a6af00 * LIFT_LANE(auVar152, 0, 8) * _DAT_0099f330 * dVar261;
          dVar105 = _UNK_00a6af08 * LIFT_LANE(auVar152, 8, 8) * _UNK_0099f338 * dVar263;
          fVar92 = (float)(LIFT_LANE(auVar246, 0, 8) * _DAT_00a6af00 * dVar261);
          fVar100 = (float)(LIFT_LANE(auVar246, 8, 8) * _UNK_00a6af08 * dVar263);
          LIFT_LANE(auVar117, 12, 4) = fVar100;
          LIFT_LANE(auVar117, 8, 4) = fVar92;
          fVar93 = (float)(_DAT_00a6af00 * LIFT_LANE(auVar216, 0, 8) * _DAT_0099f300 * dVar261);
          fVar101 = (float)(_UNK_00a6af08 * LIFT_LANE(auVar216, 8, 8) * _UNK_0099f308 * dVar263);
          LIFT_LANE(auVar176, 12, 4) = fVar101;
          LIFT_LANE(auVar176, 8, 4) = fVar93;
          LIFT_LANE(auVar167, 4, 4) = fVar207;
          LIFT_LANE(auVar167, 0, 4) = LIFT_LANE(auVar118, 4, 4);
          LIFT_LANE(auVar167, 8, 4) = fVar212;
          LIFT_LANE(auVar167, 12, 4) = fVar240;
          lift_vreg_write_part(auVar189, 4, 12, lift_vreg_read_part(auVar188, 4, 12));
          LIFT_LANE(auVar189, 0, 4) = fVar131;
          LIFT_LANE(auVar191, 12, 4) = (undefined4)((ulong)LIFT_LANE(auVar188, 8, 8) >> 0x20);
          LIFT_LANE(auVar191, 0, 8) = LIFT_LANE(auVar189, 0, 8);
          LIFT_LANE(auVar191, 8, 4) = fVar244;
          LIFT_LANE(auVar190, 8, 8) = LIFT_LANE(auVar191, 8, 8);
          LIFT_LANE(auVar190, 4, 4) = fVar203;
          LIFT_LANE(auVar190, 0, 4) = fVar131;
          lift_vreg_write_part(auVar192, 0, 12, lift_vreg_read_part(auVar190, 0, 12));
          LIFT_LANE(auVar192, 12, 4) = fVar236;
          LIFT_LANE(auVar153, 8, 8) = dVar105;
          LIFT_LANE(auVar153, 0, 8) = dVar103;
          LIFT_LANE(auVar229, 4, 4) = fVar247;
          LIFT_LANE(auVar229, 0, 4) = fVar150;
          LIFT_LANE(auVar229, 8, 4) = fVar162;
          LIFT_LANE(auVar229, 12, 4) = fVar252;
          lift_vreg_write_part(auVar119, 4, 12, lift_vreg_read_part(auVar118, 4, 12));
          LIFT_LANE(auVar119, 0, 4) = fVar221;
          LIFT_LANE(auVar121, 0, 8) = LIFT_LANE(auVar119, 0, 8);
          LIFT_LANE(auVar121, 8, 4) = fVar224;
          LIFT_LANE(auVar121, 12, 4) = fVar96;
          LIFT_LANE(auVar120, 8, 8) = LIFT_LANE(auVar121, 8, 8);
          LIFT_LANE(auVar120, 4, 4) = fVar109;
          LIFT_LANE(auVar120, 0, 4) = fVar221;
          lift_vreg_write_part(auVar122, 0, 12, lift_vreg_read_part(auVar120, 0, 12));
          LIFT_LANE(auVar122, 12, 4) = fVar114;
          fVar94 = (float)dVar103;
          fVar102 = (float)dVar105;
          puVar73[1] = CONCAT44((float)(_DAT_00a6aed0 * LIFT_LANE(auVar202, 0, 8) * _DAT_0099f310 * dVar261),
                                fVar204);
          *puVar73 = (undefined8)(CONCAT44((float)dVar5,LIFT_LANE(auVar118, 0, 4)));
          lift_vreg_write_part(auVar138, 4, 12, lift_vreg_read_part(auVar137, 4, 12));
          LIFT_LANE(auVar138, 0, 4) = fVar208;
          LIFT_LANE(auVar140, 0, 8) = LIFT_LANE(auVar138, 0, 8);
          LIFT_LANE(auVar140, 8, 4) = fVar237;
          LIFT_LANE(auVar140, 12, 4) = fVar237;
          LIFT_LANE(auVar139, 8, 8) = LIFT_LANE(auVar140, 8, 8);
          LIFT_LANE(auVar139, 0, 8) = CONCAT44((float)(dVar241 * dVar261),fVar208);
          lift_vreg_write_part(auVar141, 0, 12, lift_vreg_read_part(auVar139, 0, 12));
          LIFT_LANE(auVar141, 12, 4) = fVar232;
          lift_vreg_write_part(auVar154, 4, 12, lift_vreg_read_part(auVar153, 4, 12));
          LIFT_LANE(auVar154, 0, 4) = fVar96;
          LIFT_LANE(auVar156, 12, 4) = (undefined4)((ulong)dVar105 >> 0x20);
          LIFT_LANE(auVar156, 0, 8) = LIFT_LANE(auVar154, 0, 8);
          LIFT_LANE(auVar156, 8, 4) = fVar95;
          LIFT_LANE(auVar155, 8, 8) = LIFT_LANE(auVar156, 8, 8);
          LIFT_LANE(auVar155, 4, 4) = fVar97;
          LIFT_LANE(auVar155, 0, 4) = fVar96;
          lift_vreg_write_part(auVar157, 0, 12, lift_vreg_read_part(auVar155, 0, 12));
          LIFT_LANE(auVar157, 12, 4) = fVar98;
          lift_vreg_write_part(auVar168, 4, 12, lift_vreg_read_part(auVar167, 4, 12));
          LIFT_LANE(auVar168, 0, 4) = fVar212;
          LIFT_LANE(auVar170, 0, 8) = LIFT_LANE(auVar168, 0, 8);
          LIFT_LANE(auVar170, 8, 4) = fVar240;
          LIFT_LANE(auVar170, 12, 4) = fVar240;
          LIFT_LANE(auVar169, 8, 8) = LIFT_LANE(auVar170, 8, 8);
          LIFT_LANE(auVar169, 0, 8) = CONCAT44(fVar244,fVar212);
          lift_vreg_write_part(auVar171, 0, 12, lift_vreg_read_part(auVar169, 0, 12));
          LIFT_LANE(auVar171, 12, 4) = fVar236;
          lift_vreg_write_part(auVar177, 4, 12, lift_vreg_read_part(auVar176, 4, 12));
          LIFT_LANE(auVar177, 0, 4) = fVar93;
          LIFT_LANE(auVar179, 0, 8) = LIFT_LANE(auVar177, 0, 8);
          LIFT_LANE(auVar179, 8, 4) = fVar101;
          LIFT_LANE(auVar179, 12, 4) = fVar101;
          LIFT_LANE(auVar178, 8, 8) = LIFT_LANE(auVar179, 8, 8);
          LIFT_LANE(auVar178, 4, 4) = fVar94;
          LIFT_LANE(auVar178, 0, 4) = fVar93;
          lift_vreg_write_part(auVar180, 0, 12, lift_vreg_read_part(auVar178, 0, 12));
          LIFT_LANE(auVar180, 12, 4) = fVar102;
          lift_vreg_write_part(auVar193, 4, 12, lift_vreg_read_part(auVar192, 4, 12));
          LIFT_LANE(auVar193, 0, 4) = fVar150;
          LIFT_LANE(auVar195, 0, 8) = LIFT_LANE(auVar193, 0, 8);
          LIFT_LANE(auVar195, 8, 4) = fVar247;
          LIFT_LANE(auVar195, 12, 4) = fVar236;
          LIFT_LANE(auVar194, 8, 8) = LIFT_LANE(auVar195, 8, 8);
          LIFT_LANE(auVar194, 4, 4) = fVar163;
          LIFT_LANE(auVar194, 0, 4) = fVar150;
          lift_vreg_write_part(auVar196, 0, 12, lift_vreg_read_part(auVar194, 0, 12));
          LIFT_LANE(auVar196, 12, 4) = fVar266;
          lift_vreg_write_part(auVar112, 4, 12, lift_vreg_read_part(auVar117, 4, 12));
          LIFT_LANE(auVar112, 0, 4) = fVar92;
          LIFT_LANE(auVar166, 0, 8) = LIFT_LANE(auVar112, 0, 8);
          LIFT_LANE(auVar166, 8, 4) = fVar100;
          LIFT_LANE(auVar166, 12, 4) = fVar100;
          LIFT_LANE(auVar152, 8, 8) = LIFT_LANE(auVar166, 8, 8);
          LIFT_LANE(auVar152, 4, 4) = fVar91;
          LIFT_LANE(auVar152, 0, 4) = fVar92;
          lift_vreg_write_part(auVar175, 0, 12, lift_vreg_read_part(auVar152, 0, 12));
          LIFT_LANE(auVar175, 12, 4) = fVar99;
          puVar73[3] = (undefined8)(LIFT_LANE(auVar141, 8, 8));
          puVar73[2] = (undefined8)(LIFT_LANE(auVar139, 0, 8));
          *(float *)(puVar73 + 5) = fVar207;
          *(float *)((long)puVar73 + 0x2c) = fVar203;
          *(float *)(puVar73 + 4) = LIFT_LANE(auVar118, 4, 4);
          *(float *)((long)puVar73 + 0x24) = fVar131;
          lift_vreg_write_part(auVar123, 4, 12, lift_vreg_read_part(auVar122, 4, 12));
          LIFT_LANE(auVar123, 0, 4) = fVar108;
          LIFT_LANE(auVar125, 0, 8) = LIFT_LANE(auVar123, 0, 8);
          LIFT_LANE(auVar125, 8, 4) = fVar104;
          LIFT_LANE(auVar125, 12, 4) = fVar114;
          LIFT_LANE(auVar124, 8, 8) = LIFT_LANE(auVar125, 8, 8);
          LIFT_LANE(auVar124, 4, 4) = fVar224;
          LIFT_LANE(auVar124, 0, 4) = fVar108;
          lift_vreg_write_part(auVar126, 0, 12, lift_vreg_read_part(auVar124, 0, 12));
          LIFT_LANE(auVar126, 12, 4) = fVar114;
          lift_vreg_write_part(auVar239, 4, 12, lift_vreg_read_part(auVar229, 4, 12));
          LIFT_LANE(auVar239, 0, 4) = fVar162;
          LIFT_LANE(auVar249, 0, 8) = LIFT_LANE(auVar239, 0, 8);
          LIFT_LANE(auVar249, 8, 4) = fVar252;
          LIFT_LANE(auVar249, 12, 4) = fVar252;
          LIFT_LANE(auVar243, 8, 8) = LIFT_LANE(auVar249, 8, 8);
          LIFT_LANE(auVar243, 4, 4) = fVar172;
          LIFT_LANE(auVar243, 0, 4) = fVar162;
          lift_vreg_write_part(auVar235, 0, 12, lift_vreg_read_part(auVar243, 0, 12));
          LIFT_LANE(auVar235, 12, 4) = fVar271;
          puVar73[7] = (undefined8)(LIFT_LANE(auVar171, 8, 8));
          puVar73[6] = (undefined8)(LIFT_LANE(auVar169, 0, 8));
          lift_vreg_write_part(auVar158, 4, 12, lift_vreg_read_part(auVar157, 4, 12));
          LIFT_LANE(auVar158, 0, 4) = fVar95;
          LIFT_LANE(auVar160, 0, 8) = LIFT_LANE(auVar158, 0, 8);
          LIFT_LANE(auVar160, 8, 4) = fVar98;
          LIFT_LANE(auVar160, 12, 4) = fVar98;
          LIFT_LANE(auVar159, 8, 8) = LIFT_LANE(auVar160, 8, 8);
          LIFT_LANE(auVar159, 0, 8) = CONCAT44((float)(dVar260 * dVar263),fVar95);
          lift_vreg_write_part(auVar161, 0, 12, lift_vreg_read_part(auVar159, 0, 12));
          LIFT_LANE(auVar161, 12, 4) = (float)(dVar257 * dVar263);
          lift_vreg_write_part(auVar142, 4, 12, lift_vreg_read_part(auVar141, 4, 12));
          LIFT_LANE(auVar142, 0, 4) = fVar92;
          LIFT_LANE(auVar144, 0, 8) = LIFT_LANE(auVar142, 0, 8);
          LIFT_LANE(auVar144, 8, 4) = fVar91;
          LIFT_LANE(auVar144, 12, 4) = fVar232;
          LIFT_LANE(auVar143, 8, 8) = LIFT_LANE(auVar144, 8, 8);
          LIFT_LANE(auVar143, 4, 4) = fVar93;
          LIFT_LANE(auVar143, 0, 4) = fVar92;
          lift_vreg_write_part(auVar145, 0, 12, lift_vreg_read_part(auVar143, 0, 12));
          LIFT_LANE(auVar145, 12, 4) = fVar94;
          *(float *)(puVar73 + 9) = (float)(dVar268 * dVar261);
          *(float *)((long)puVar73 + 0x4c) = (float)(dVar248 * dVar261);
          *(float *)(puVar73 + 8) = fVar90;
          *(float *)((long)puVar73 + 0x44) = (float)(dVar272 * dVar261);
          lift_vreg_write_part(auVar197, 4, 12, lift_vreg_read_part(auVar196, 4, 12));
          LIFT_LANE(auVar197, 0, 4) = fVar247;
          LIFT_LANE(auVar199, 0, 8) = LIFT_LANE(auVar197, 0, 8);
          LIFT_LANE(auVar199, 8, 4) = fVar266;
          LIFT_LANE(auVar199, 12, 4) = fVar266;
          LIFT_LANE(auVar198, 8, 8) = LIFT_LANE(auVar199, 8, 8);
          LIFT_LANE(auVar198, 0, 8) = CONCAT44((float)(dVar227 * dVar261),fVar247);
          lift_vreg_write_part(auVar200, 0, 12, lift_vreg_read_part(auVar198, 0, 12));
          LIFT_LANE(auVar200, 12, 4) = fVar109;
          lift_vreg_write_part(auVar202, 4, 12, lift_vreg_read_part(auVar175, 4, 12));
          LIFT_LANE(auVar202, 0, 4) = fVar100;
          LIFT_LANE(auVar209, 0, 8) = LIFT_LANE(auVar202, 0, 8);
          LIFT_LANE(auVar209, 8, 4) = fVar99;
          LIFT_LANE(auVar209, 12, 4) = fVar99;
          LIFT_LANE(auVar206, 8, 8) = LIFT_LANE(auVar209, 8, 8);
          LIFT_LANE(auVar206, 4, 4) = fVar101;
          LIFT_LANE(auVar206, 0, 4) = fVar100;
          lift_vreg_write_part(auVar187, 0, 12, lift_vreg_read_part(auVar206, 0, 12));
          LIFT_LANE(auVar187, 12, 4) = fVar102;
          lift_vreg_write_part(auVar181, 4, 12, lift_vreg_read_part(auVar180, 4, 12));
          LIFT_LANE(auVar181, 0, 4) = fVar162;
          LIFT_LANE(auVar183, 0, 8) = LIFT_LANE(auVar181, 0, 8);
          LIFT_LANE(auVar183, 8, 4) = fVar172;
          LIFT_LANE(auVar183, 12, 4) = fVar102;
          LIFT_LANE(auVar182, 8, 8) = LIFT_LANE(auVar183, 8, 8);
          LIFT_LANE(auVar182, 0, 8) = CONCAT44(fVar108,fVar162);
          lift_vreg_write_part(auVar184, 0, 12, lift_vreg_read_part(auVar182, 0, 12));
          LIFT_LANE(auVar184, 12, 4) = fVar224;
          *(float *)(puVar73 + 0xb) = (float)(dVar7 * dVar261);
          *(float *)((long)puVar73 + 0x5c) = (float)(dVar254 * dVar261);
          *(float *)(puVar73 + 10) = (float)(dVar8 * dVar261);
          *(float *)((long)puVar73 + 0x54) = (float)(dVar258 * dVar261);
          *(float *)(puVar73 + 0xd) = fVar97;
          *(float *)((long)puVar73 + 0x6c) = (float)(dVar253 * dVar263);
          *(float *)(puVar73 + 0xc) = fVar96;
          *(float *)((long)puVar73 + 100) = (float)(dVar276 * dVar263);
          lift_vreg_write_part(auVar256, 4, 12, lift_vreg_read_part(auVar235, 4, 12));
          LIFT_LANE(auVar256, 0, 4) = fVar252;
          LIFT_LANE(auVar113, 0, 8) = LIFT_LANE(auVar256, 0, 8);
          LIFT_LANE(auVar113, 8, 4) = fVar271;
          LIFT_LANE(auVar113, 12, 4) = fVar271;
          LIFT_LANE(auVar270, 8, 8) = LIFT_LANE(auVar113, 8, 8);
          LIFT_LANE(auVar270, 0, 8) = CONCAT44(fVar104,fVar252);
          lift_vreg_write_part(auVar251, 0, 12, lift_vreg_read_part(auVar270, 0, 12));
          LIFT_LANE(auVar251, 12, 4) = fVar114;
          puVar73[0xf] = (undefined8)(LIFT_LANE(auVar161, 8, 8));
          puVar73[0xe] = (undefined8)(LIFT_LANE(auVar159, 0, 8));
          *(float *)(puVar73 + 0x11) = fVar163;
          *(float *)((long)puVar73 + 0x8c) = fVar221;
          *(float *)(puVar73 + 0x10) = fVar150;
          *(float *)((long)puVar73 + 0x84) = (float)(dVar110 * dVar261);
          puVar73[0x13] = (undefined8)(LIFT_LANE(auVar200, 8, 8));
          puVar73[0x12] = (undefined8)(LIFT_LANE(auVar198, 0, 8));
          lift_vreg_write_part(auVar146, 4, 12, lift_vreg_read_part(auVar145, 4, 12));
          LIFT_LANE(auVar146, 0, 4) = fVar91;
          LIFT_LANE(auVar148, 0, 8) = LIFT_LANE(auVar146, 0, 8);
          LIFT_LANE(auVar148, 8, 4) = fVar94;
          LIFT_LANE(auVar148, 12, 4) = fVar94;
          LIFT_LANE(auVar147, 8, 8) = LIFT_LANE(auVar148, 8, 8);
          LIFT_LANE(auVar147, 0, 8) = CONCAT44((float)(dVar264 * dVar261),fVar91);
          lift_vreg_write_part(auVar149, 0, 12, lift_vreg_read_part(auVar147, 0, 12));
          LIFT_LANE(auVar149, 12, 4) = (float)(dVar273 * dVar261);
          puVar73[0x15] = (undefined8)(LIFT_LANE(auVar184, 8, 8));
          puVar73[0x14] = (undefined8)(LIFT_LANE(auVar182, 0, 8));
          lift_vreg_write_part(auVar127, 4, 12, lift_vreg_read_part(auVar126, 4, 12));
          LIFT_LANE(auVar127, 0, 4) = fVar100;
          LIFT_LANE(auVar129, 0, 8) = LIFT_LANE(auVar127, 0, 8);
          LIFT_LANE(auVar129, 8, 4) = fVar101;
          LIFT_LANE(auVar129, 12, 4) = fVar114;
          LIFT_LANE(auVar128, 8, 8) = LIFT_LANE(auVar129, 8, 8);
          LIFT_LANE(auVar128, 0, 8) = CONCAT44((float)(dVar220 * dVar263),fVar100);
          lift_vreg_write_part(auVar130, 0, 12, lift_vreg_read_part(auVar128, 0, 12));
          LIFT_LANE(auVar130, 12, 4) = (float)LIFT_LANE(auVar188, 8, 8);
          puVar73[0x17] = (undefined8)(LIFT_LANE(auVar251, 8, 8));
          puVar73[0x16] = (undefined8)(LIFT_LANE(auVar270, 0, 8));
          lift_vreg_write_part(auVar211, 4, 12, lift_vreg_read_part(auVar187, 4, 12));
          LIFT_LANE(auVar211, 0, 4) = fVar99;
          LIFT_LANE(auVar216, 0, 8) = LIFT_LANE(auVar211, 0, 8);
          LIFT_LANE(auVar216, 8, 4) = fVar102;
          LIFT_LANE(auVar216, 12, 4) = fVar102;
          LIFT_LANE(auVar214, 8, 8) = LIFT_LANE(auVar216, 8, 8);
          LIFT_LANE(auVar214, 0, 8) = CONCAT44((float)(dVar265 * dVar263),fVar99);
          lift_vreg_write_part(auVar219, 0, 12, lift_vreg_read_part(auVar214, 0, 12));
          LIFT_LANE(auVar219, 12, 4) = (float)(dVar277 * dVar263);
          puVar73[0x19] = (undefined8)(CONCAT44((float)LIFT_LANE(auVar188, 0, 8),fVar93));
          puVar73[0x18] = (undefined8)(CONCAT44((float)(dVar217 * dVar261),fVar92));
          puVar73[0x1b] = (undefined8)(LIFT_LANE(auVar149, 8, 8));
          puVar73[0x1a] = (undefined8)(LIFT_LANE(auVar147, 0, 8));
          puVar73[0x1d] = (undefined8)(LIFT_LANE(auVar130, 8, 8));
          puVar73[0x1c] = (undefined8)(LIFT_LANE(auVar128, 0, 8));
          puVar73[0x1f] = (undefined8)(LIFT_LANE(auVar219, 8, 8));
          puVar73[0x1e] = (undefined8)(LIFT_LANE(auVar214, 0, 8));
        }
        else if (iVar88 == 0) {
          puVar79 = (uint *)(*(uint **)(lVar83 + 0x58));
          uVar74 = -((ulong)puVar79 >> 2 & 3);
          uVar3 = (uint)uVar74 & 3;
          if ((uVar74 & 3) == 0) {
            uVar77 = 0;
            uVar74 = 0;
            iVar78 = 0x40;
            iVar87 = 0x40;
            iVar82 = 8;
            iVar81 = 0x40;
          }
          else {
            *puVar79 = (uint)*(ushort *)*pauVar76;
            uVar77 = uVar3;
            if (uVar3 == 1) {
              iVar78 = 0x3f;
            }
            else {
              puVar79[1] = (uint)*(ushort *)(*pauVar76 + 2);
              if (uVar3 == 3) {
                iVar78 = 0x3d;
                puVar79[2] = (uint)*(ushort *)(*pauVar76 + 4);
              }
              else {
                iVar78 = 0x3e;
                uVar77 = 2;
              }
            }
            uVar74 = (ulong)uVar3;
            iVar82 = 7;
            iVar87 = 0x40 - uVar3;
            iVar81 = 0x38;
          }
          puVar1 = (ushort *)(*pauVar76 + uVar74 * 2);
          puVar2 = (ulong *)(puVar79 + uVar74);
          uVar6 = *(undefined8 *)(puVar1 + 0x14);
          uVar4 = *(undefined8 *)(puVar1 + 0x10);
          uVar41 = puVar1[0x18];
          uVar42 = puVar1[0x19];
          uVar43 = puVar1[0x1a];
          uVar44 = puVar1[0x1b];
          uVar45 = puVar1[0x1c];
          uVar46 = puVar1[0x1d];
          uVar47 = puVar1[0x1e];
          uVar48 = puVar1[0x1f];
          uVar49 = puVar1[0x28];
          uVar50 = puVar1[0x29];
          uVar51 = puVar1[0x2a];
          uVar52 = puVar1[0x2b];
          uVar53 = puVar1[0x2c];
          uVar54 = puVar1[0x2d];
          uVar55 = puVar1[0x2e];
          uVar56 = puVar1[0x2f];
          uVar57 = puVar1[0x20];
          uVar58 = puVar1[0x21];
          uVar59 = puVar1[0x22];
          uVar60 = puVar1[0x23];
          uVar61 = puVar1[0x24];
          uVar62 = puVar1[0x25];
          uVar63 = puVar1[0x26];
          uVar64 = puVar1[0x27];
          uVar65 = puVar1[8];
          uVar66 = puVar1[9];
          uVar67 = puVar1[10];
          uVar68 = puVar1[0xb];
          uVar69 = puVar1[0xc];
          uVar70 = puVar1[0xd];
          uVar71 = puVar1[0xe];
          uVar72 = puVar1[0xf];
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(puVar1[1],(uint)*puVar1));
          LIFT_LANE(auVar9, 8, 2) = puVar1[2];
          LIFT_LANE(auVar9, 0, 8) = uVar74;
          LIFT_LANE(auVar9, 10, 2) = 0;
          LIFT_LANE(auVar9, 12, 2) = puVar1[3];
          auVar107 = *(undefined1 (*) [16])(puVar1 + 0x30);
          uVar106 = (decltype(uVar106))CONCAT26(0,CONCAT24(puVar1[5],(uint)puVar1[4]));
          LIFT_LANE(auVar10, 8, 2) = puVar1[6];
          LIFT_LANE(auVar10, 0, 8) = uVar106;
          LIFT_LANE(auVar10, 10, 2) = 0;
          LIFT_LANE(auVar10, 12, 2) = puVar1[7];
          uVar115 = (decltype(uVar115))CONCAT26(0,CONCAT24((short)((ulong)uVar4 >> 0x10),(uint)(ushort)uVar4));
          LIFT_LANE(auVar11, 8, 2) = (short)((ulong)uVar4 >> 0x20);
          LIFT_LANE(auVar11, 0, 8) = uVar115;
          LIFT_LANE(auVar11, 10, 2) = 0;
          LIFT_LANE(auVar11, 12, 2) = (short)((ulong)uVar4 >> 0x30);
          puVar2[1] = (ulong)lift_vreg_read_part(auVar9, 8, 6);
          *puVar2 = uVar74;
          uVar185 = (decltype(uVar185))CONCAT26(0,CONCAT24(uVar66,(uint)uVar65));
          LIFT_LANE(auVar12, 8, 2) = uVar67;
          LIFT_LANE(auVar12, 0, 8) = uVar185;
          LIFT_LANE(auVar12, 10, 2) = 0;
          LIFT_LANE(auVar12, 12, 2) = uVar68;
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(uVar70,(uint)uVar69));
          LIFT_LANE(auVar13, 8, 2) = uVar71;
          LIFT_LANE(auVar13, 0, 8) = uVar74;
          LIFT_LANE(auVar13, 10, 2) = 0;
          LIFT_LANE(auVar13, 12, 2) = uVar72;
          uVar164 = (decltype(uVar164))CONCAT26(0,CONCAT24(uVar42,(uint)uVar41));
          LIFT_LANE(auVar14, 8, 2) = uVar43;
          LIFT_LANE(auVar14, 0, 8) = uVar164;
          LIFT_LANE(auVar14, 10, 2) = 0;
          LIFT_LANE(auVar14, 12, 2) = uVar44;
          puVar2[3] = (ulong)lift_vreg_read_part(auVar10, 8, 6);
          puVar2[2] = uVar106;
          puVar2[5] = (ulong)lift_vreg_read_part(auVar12, 8, 6);
          puVar2[4] = uVar185;
          puVar2[7] = (ulong)lift_vreg_read_part(auVar13, 8, 6);
          puVar2[6] = uVar74;
          uVar106 = (decltype(uVar106))CONCAT26(0,CONCAT24(uVar46,(uint)uVar45));
          LIFT_LANE(auVar15, 8, 2) = uVar47;
          LIFT_LANE(auVar15, 0, 8) = uVar106;
          LIFT_LANE(auVar15, 10, 2) = 0;
          LIFT_LANE(auVar15, 12, 2) = uVar48;
          puVar2[9] = (ulong)lift_vreg_read_part(auVar11, 8, 6);
          puVar2[8] = uVar115;
          uVar115 = (decltype(uVar115))CONCAT26(0,CONCAT24(uVar58,(uint)uVar57));
          LIFT_LANE(auVar16, 8, 2) = uVar59;
          LIFT_LANE(auVar16, 0, 8) = uVar115;
          LIFT_LANE(auVar16, 10, 2) = 0;
          LIFT_LANE(auVar16, 12, 2) = uVar60;
          puVar2[0xb] = (ulong)CONCAT24((short)((ulong)uVar6 >> 0x30),
                                        (uint)(ushort)((ulong)uVar6 >> 0x20));
          puVar2[10] = (ulong)CONCAT24((short)((ulong)uVar6 >> 0x10),(uint)(ushort)uVar6);
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(uVar62,(uint)uVar61));
          LIFT_LANE(auVar17, 8, 2) = uVar63;
          LIFT_LANE(auVar17, 0, 8) = uVar74;
          LIFT_LANE(auVar17, 10, 2) = 0;
          LIFT_LANE(auVar17, 12, 2) = uVar64;
          puVar2[0xd] = (ulong)lift_vreg_read_part(auVar14, 8, 6);
          puVar2[0xc] = uVar164;
          puVar2[0xf] = (ulong)lift_vreg_read_part(auVar15, 8, 6);
          puVar2[0xe] = uVar106;
          uVar106 = (decltype(uVar106))CONCAT26(0,CONCAT24(uVar54,(uint)uVar53));
          LIFT_LANE(auVar18, 8, 2) = uVar55;
          LIFT_LANE(auVar18, 0, 8) = uVar106;
          LIFT_LANE(auVar18, 10, 2) = 0;
          LIFT_LANE(auVar18, 12, 2) = uVar56;
          puVar2[0x11] = (ulong)lift_vreg_read_part(auVar16, 8, 6);
          puVar2[0x10] = uVar115;
          uVar115 = (decltype(uVar115))CONCAT26(0,CONCAT24(LIFT_LANE(auVar107, 2, 2),(uint)(ulong)LIFT_LANE(auVar107, 0, 2)));
          LIFT_LANE(auVar19, 8, 2) = LIFT_LANE(auVar107, 4, 2);
          LIFT_LANE(auVar19, 0, 8) = uVar115;
          LIFT_LANE(auVar19, 10, 2) = 0;
          LIFT_LANE(auVar19, 12, 2) = LIFT_LANE(auVar107, 6, 2);
          puVar2[0x13] = (ulong)lift_vreg_read_part(auVar17, 8, 6);
          puVar2[0x12] = uVar74;
          uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(LIFT_LANE(auVar107, 10, 2),(uint)(ulong)LIFT_LANE(auVar107, 8, 2)));
          LIFT_LANE(auVar20, 8, 2) = LIFT_LANE(auVar107, 12, 2);
          LIFT_LANE(auVar20, 0, 8) = uVar74;
          LIFT_LANE(auVar20, 10, 2) = 0;
          LIFT_LANE(auVar20, 12, 2) = LIFT_LANE(auVar107, 14, 2);
          puVar2[0x15] = (ulong)CONCAT24(uVar52,(uint)uVar51);
          puVar2[0x14] = (ulong)CONCAT24(uVar50,(uint)uVar49);
          puVar2[0x17] = (ulong)lift_vreg_read_part(auVar18, 8, 6);
          puVar2[0x16] = uVar106;
          puVar2[0x19] = (ulong)lift_vreg_read_part(auVar19, 8, 6);
          puVar2[0x18] = uVar115;
          puVar2[0x1b] = (ulong)lift_vreg_read_part(auVar20, 8, 6);
          puVar2[0x1a] = uVar74;
          if (iVar82 == 8) {
            auVar107 = *(undefined1 (*) [16])(puVar1 + 0x38);
            uVar106 = (decltype(uVar106))CONCAT26(0,CONCAT24(LIFT_LANE(auVar107, 2, 2),(uint)(ulong)LIFT_LANE(auVar107, 0, 2)));
            LIFT_LANE(auVar21, 8, 2) = LIFT_LANE(auVar107, 4, 2);
            LIFT_LANE(auVar21, 0, 8) = uVar106;
            LIFT_LANE(auVar21, 10, 2) = 0;
            LIFT_LANE(auVar21, 12, 2) = LIFT_LANE(auVar107, 6, 2);
            uVar74 = (decltype(uVar74))CONCAT26(0,CONCAT24(LIFT_LANE(auVar107, 10, 2),(uint)(ulong)LIFT_LANE(auVar107, 8, 2)));
            LIFT_LANE(auVar22, 8, 2) = LIFT_LANE(auVar107, 12, 2);
            LIFT_LANE(auVar22, 0, 8) = uVar74;
            LIFT_LANE(auVar22, 10, 2) = 0;
            LIFT_LANE(auVar22, 12, 2) = LIFT_LANE(auVar107, 14, 2);
            puVar2[0x1d] = (ulong)lift_vreg_read_part(auVar21, 8, 6);
            puVar2[0x1c] = uVar106;
            puVar2[0x1f] = (ulong)lift_vreg_read_part(auVar22, 8, 6);
            puVar2[0x1e] = uVar74;
          }
          uVar77 = iVar81 + uVar77;
          iVar78 = iVar78 - iVar81;
          if (iVar81 != iVar87) {
            puVar79[(int)uVar77] = (uint)*(ushort *)(*pauVar76 + (long)(int)uVar77 * 2);
            if (iVar78 != 1) {
              puVar79[(ulong)uVar77 + 1] =
                   (uint)*(ushort *)(*pauVar76 + (long)(int)(uVar77 + 1) * 2);
              if (iVar78 != 2) {
                puVar79[(ulong)uVar77 + 2] =
                     (uint)*(ushort *)(*pauVar76 + (long)(int)(uVar77 + 2) * 2);
                if (iVar78 != 3) {
                  puVar79[(ulong)uVar77 + 3] =
                       (uint)*(ushort *)(*pauVar76 + (long)(int)(uVar77 + 3) * 2);
                  if (iVar78 != 4) {
                    puVar79[(ulong)uVar77 + 4] =
                         (uint)*(ushort *)(*pauVar76 + (long)(int)(uVar77 + 4) * 2);
                    if (iVar78 != 5) {
                      puVar79[(ulong)uVar77 + 5] =
                           (uint)*(ushort *)(*pauVar76 + (long)(int)(uVar77 + 5) * 2);
                      if (iVar78 != 6) {
                        puVar79[(ulong)uVar77 + 6] =
                             (uint)*(ushort *)(*pauVar76 + (long)(int)(uVar77 + 6) * 2);
                      }
                    }
                  }
                }
              }
            }
          }
        }
        else {
          puVar73 = (undefined8 *)*param_1;
          *(undefined4 *)(puVar73 + 5) = 0x31;
          lift_fcall((unsigned long)(*puVar73), param_1);
        }
      }
      iVar85 = iVar85 + 1;
      lVar83 = lVar83 + 0x60;
      piVar86 = (int *)(piVar86 + 1);
      iVar87 = iVar88;
    } while (iVar85 < (int)param_1[7]);
  }
  return;
}


static lift_fn_register lift_reg_FUN_0099e480(0x89e480UL, (void *)static_cast<void (*)(long *)>(&FUN_0099e480));
