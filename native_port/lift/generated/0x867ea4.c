#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long etc1_decode_block(...);
// etc1_decode_image @ 0x867ea4

unsigned long etc1_decode_image(long param_1,long param_2,uint param_3,int param_4,uint param_5,int param_6)

{
  ulong uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  long lVar5;
  int iVar6;
  uint3 uVar7;
  int iVar8;
  int iVar9;
  byte *pbVar27;
  byte *pbVar26;
  byte *pbVar25;
  byte *pbVar24;
  byte *pbVar23;
  byte *pbVar22;
  byte *pbVar21;
  byte *pbVar20;
  byte *pbVar19;
  byte *pbVar18;
  byte *pbVar17;
  byte *pbVar16;
  byte *pbVar15;
  byte *pbVar14;
  byte *pbVar13;
  byte *pbVar12;
  byte *pbVar11;
  byte *pbVar10;
  byte *pbVar28;
  byte *__dest;
  undefined8 uVar29;
  byte *__src;
  uint uVar30;
  uint uVar31;
  uint uVar32;
  ulong uVar33;
  ulong uVar34;
  int iVar35;
  ulong uVar36;
  int iVar37;
  uint uVar38;
  uint uVar39;
  uint uVar40;
  ulong uVar41;
  ulong uVar42;
  int iVar43;
  ulong uVar44;
  ulong uVar45;
  uint uVar46;
  byte bVar47;
  byte bVar48;
  byte bVar49;
  byte bVar50;
  byte bVar51;
  byte bVar52;
  byte bVar53;
  byte bVar54;
  byte bVar55;
  byte bVar56;
  byte bVar57;
  byte bVar58;
  byte bVar59;
  byte bVar60;
  byte bVar61;
  byte bVar62;
  byte bVar63;
  byte bVar64;
  byte bVar65;
  byte bVar66;
  byte bVar67;
  byte bVar68;
  byte bVar69;
  byte bVar70;
  byte bVar71;
  byte bVar72;
  byte bVar73;
  byte bVar74;
  byte bVar75;
  byte bVar76;
  byte bVar77;
  int iVar78;
  int iVar79;
  uint3 uVar80;
  int iVar81;
  int iVar82;
  int iVar83;
  int iVar84;
  int iVar85;
  int iVar86;
  int iVar87;
  int iVar88;
  int iVar89;
  int iVar90;
  uint local_134;
  byte local_a0 [48];
  long local_70;
  
  lVar5 = tpidr_el0;
  local_70 = *(long *)(lVar5 + 0x28);
  if ((param_5 & 0xfffffffe) == 2) {
    uVar3 = param_4 + 3U & 0xfffffffc;
    if (uVar3 != 0) {
      uVar2 = param_3 + 3 & 0xfffffffc;
      iVar35 = 0;
      uVar46 = 0;
      local_134 = 0;
      do {
        uVar31 = param_4 - uVar46;
        if (3 < uVar31) {
          uVar31 = 4;
        }
        if (uVar2 != 0) {
          uVar30 = 0;
          iVar37 = 0;
          uVar42 = 0;
          uVar38 = param_3;
          do {
            uVar4 = uVar38 - 4;
            uVar39 = param_3 + iVar37 * -4;
            uVar40 = param_3 - (int)uVar42;
            if (3 < uVar38) {
              uVar38 = 4;
            }
            if (3 < uVar39) {
              uVar39 = 4;
            }
            if (3 < uVar40) {
              uVar40 = 4;
            }
            etc1_decode_block(param_1,local_a0);
            param_1 = param_1 + 8;
            if (uVar31 != 0) {
              uVar33 = (ulong)(param_5 * 4 * iVar37);
              uVar36 = (ulong)(uVar39 - 1);
              uVar1 = uVar36 + 1;
              uVar41 = uVar1 & 0x1fffffff0;
              uVar45 = 0;
              uVar44 = 0;
              uVar39 = local_134;
              do {
                iVar43 = (int)uVar44;
                __src = (byte *)(local_a0 + (uint)(iVar43 * 0xc));
                __dest = (byte *)(param_2 + (ulong)((int)uVar42 * param_5) +
                                 (ulong)((uVar46 + iVar43) * param_6));
                if (param_5 == 3) {
                  memcpy(__dest,__src,(ulong)(uVar40 * 3));
                }
                else if (uVar40 != 0) {
                  if ((uVar1 < 0x10) ||
                     ((uVar34 = (ulong)(uint)(iVar35 * param_6 * 4 + iVar43 * param_6),
                      param_2 + uVar33 + uVar34 <
                      ((ulong)local_a0 | 3) + uVar36 * 3 + (ulong)(uint)(iVar43 * 0xc) &&
                      (__src < (byte *)(param_2 + 2 + uVar36 * 2 + uVar33 + uVar34))))) {
                    uVar32 = 0;
                  }
                  else {
                    __dest = (byte *)(__dest + uVar41 * 2);
                    pbVar27 = (byte *)(local_a0 + (uVar45 & 0x3fffffff) * 4);
                    pbVar28 = (byte *)(param_2 + (ulong)uVar30 + (ulong)uVar39);
                    __src = (byte *)(__src + uVar41 * 3);
                    uVar34 = (ulong)(uVar38 - 1) + 1 & 0x1fffffff0;
                    do {
                      bVar47 = *pbVar27;
                      pbVar10 = (byte *)(pbVar27 + 1);
                      pbVar11 = (byte *)(pbVar27 + 2);
                      bVar48 = pbVar27[3];
                      pbVar12 = (byte *)(pbVar27 + 4);
                      bVar63 = pbVar27[5];
                      bVar49 = pbVar27[6];
                      pbVar13 = (byte *)(pbVar27 + 7);
                      bVar64 = pbVar27[8];
                      bVar50 = pbVar27[9];
                      pbVar14 = (byte *)(pbVar27 + 10);
                      bVar65 = pbVar27[0xb];
                      bVar51 = pbVar27[0xc];
                      pbVar15 = (byte *)(pbVar27 + 0xd);
                      bVar66 = pbVar27[0xe];
                      bVar52 = pbVar27[0xf];
                      pbVar16 = (byte *)(pbVar27 + 0x10);
                      bVar67 = pbVar27[0x11];
                      bVar53 = pbVar27[0x12];
                      pbVar17 = (byte *)(pbVar27 + 0x13);
                      bVar68 = pbVar27[0x14];
                      bVar54 = pbVar27[0x15];
                      pbVar18 = (byte *)(pbVar27 + 0x16);
                      bVar69 = pbVar27[0x17];
                      bVar55 = pbVar27[0x18];
                      pbVar19 = (byte *)(pbVar27 + 0x19);
                      bVar70 = pbVar27[0x1a];
                      bVar56 = pbVar27[0x1b];
                      pbVar20 = (byte *)(pbVar27 + 0x1c);
                      bVar71 = pbVar27[0x1d];
                      bVar57 = pbVar27[0x1e];
                      pbVar21 = (byte *)(pbVar27 + 0x1f);
                      bVar72 = pbVar27[0x20];
                      bVar58 = pbVar27[0x21];
                      pbVar22 = (byte *)(pbVar27 + 0x22);
                      bVar73 = pbVar27[0x23];
                      bVar59 = pbVar27[0x24];
                      pbVar23 = (byte *)(pbVar27 + 0x25);
                      bVar74 = pbVar27[0x26];
                      bVar60 = pbVar27[0x27];
                      pbVar24 = (byte *)(pbVar27 + 0x28);
                      bVar75 = pbVar27[0x29];
                      bVar61 = pbVar27[0x2a];
                      pbVar25 = (byte *)(pbVar27 + 0x2b);
                      bVar76 = pbVar27[0x2c];
                      bVar62 = pbVar27[0x2d];
                      pbVar26 = (byte *)(pbVar27 + 0x2e);
                      bVar77 = pbVar27[0x2f];
                      pbVar27 = (byte *)(pbVar27 + 0x30);
                      uVar34 = uVar34 - 0x10;
                      uVar80 = (decltype(uVar80))CONCAT12(*pbVar21 >> 2,CONCAT11(*pbVar20 >> 2,*pbVar19 >> 2));
                      uVar7 = (decltype(uVar7))CONCAT12(*pbVar13 >> 2,CONCAT11(*pbVar12 >> 2,*pbVar10 >> 2));
                      iVar83 = (uVar80 & 0xff) << 5;
                      iVar84 = ((uVar80 & 0xff00) >> 8) << 5;
                      iVar85 = (uint)(*pbVar21 >> 2) << 5;
                      iVar86 = (uint)(*pbVar22 >> 2) << 5;
                      iVar87 = (uVar7 & 0xff) << 5;
                      iVar88 = ((uVar7 & 0xff00) >> 8) << 5;
                      iVar89 = (uint)(*pbVar13 >> 2) << 5;
                      iVar90 = (uint)(*pbVar14 >> 2) << 5;
                      iVar8 = (CONCAT12(*pbVar24 >> 2,(ushort)(*pbVar23 >> 2)) & 0xffff) << 5;
                      iVar9 = (uint)(*pbVar24 >> 2) << 5;
                      iVar81 = (uint)(*pbVar25 >> 2) << 5;
                      iVar82 = (uint)(*pbVar26 >> 2) << 5;
                      iVar43 = (CONCAT12(*pbVar16 >> 2,(ushort)(*pbVar15 >> 2)) & 0xffff) << 5;
                      iVar6 = (uint)(*pbVar16 >> 2) << 5;
                      iVar78 = (uint)(*pbVar17 >> 2) << 5;
                      iVar79 = (uint)(*pbVar18 >> 2) << 5;
                      *pbVar28 = *pbVar11 >> 3 | (byte)iVar87;
                      pbVar28[1] = (byte)((uint)iVar87 >> 8) |
                                   (byte)(((CONCAT12(bVar48 >> 3,(ushort)(bVar47 >> 3)) & 0xffff) <<
                                          0xb) >> 8);
                      pbVar28[2] = bVar63 >> 3 | (byte)iVar88;
                      pbVar28[3] = (byte)((uint)iVar88 >> 8) |
                                   (byte)(((uint)(bVar48 >> 3) << 0xb) >> 8);
                      pbVar28[4] = bVar64 >> 3 | (byte)iVar89;
                      pbVar28[5] = (byte)((uint)iVar89 >> 8) |
                                   (byte)(((CONCAT12(bVar50 >> 3,(ushort)(bVar49 >> 3)) & 0xffff) <<
                                          0xb) >> 8);
                      pbVar28[6] = bVar65 >> 3 | (byte)iVar90;
                      pbVar28[7] = (byte)((uint)iVar90 >> 8) |
                                   (byte)(((uint)(bVar50 >> 3) << 0xb) >> 8);
                      pbVar28[8] = bVar66 >> 3 | (byte)iVar43;
                      pbVar28[9] = (byte)((uint)iVar43 >> 8) |
                                   (byte)(((CONCAT12(bVar52 >> 3,(ushort)(bVar51 >> 3)) & 0xffff) <<
                                          0xb) >> 8);
                      pbVar28[10] = bVar67 >> 3 | (byte)iVar6;
                      pbVar28[0xb] = (byte)((uint)iVar6 >> 8) |
                                     (byte)(((uint)(bVar52 >> 3) << 0xb) >> 8);
                      pbVar28[0xc] = bVar68 >> 3 | (byte)iVar78;
                      pbVar28[0xd] = (byte)((uint)iVar78 >> 8) |
                                     (byte)(((uint)(bVar53 >> 3) << 0xb) >> 8);
                      pbVar28[0xe] = bVar69 >> 3 | (byte)iVar79;
                      pbVar28[0xf] = (byte)((uint)iVar79 >> 8) |
                                     (byte)(((uint)(bVar54 >> 3) << 0xb) >> 8);
                      pbVar28[0x10] = bVar70 >> 3 | (byte)iVar83;
                      pbVar28[0x11] =
                           (byte)((uint)iVar83 >> 8) |
                           (byte)(((CONCAT12(bVar56 >> 3,(ushort)(bVar55 >> 3)) & 0xffff) << 0xb) >>
                                 8);
                      pbVar28[0x12] = bVar71 >> 3 | (byte)iVar84;
                      pbVar28[0x13] =
                           (byte)((uint)iVar84 >> 8) | (byte)(((uint)(bVar56 >> 3) << 0xb) >> 8);
                      pbVar28[0x14] = bVar72 >> 3 | (byte)iVar85;
                      pbVar28[0x15] =
                           (byte)((uint)iVar85 >> 8) |
                           (byte)(((CONCAT12(bVar58 >> 3,(ushort)(bVar57 >> 3)) & 0xffff) << 0xb) >>
                                 8);
                      pbVar28[0x16] = bVar73 >> 3 | (byte)iVar86;
                      pbVar28[0x17] =
                           (byte)((uint)iVar86 >> 8) | (byte)(((uint)(bVar58 >> 3) << 0xb) >> 8);
                      pbVar28[0x18] = bVar74 >> 3 | (byte)iVar8;
                      pbVar28[0x19] =
                           (byte)((uint)iVar8 >> 8) |
                           (byte)(((CONCAT12(bVar60 >> 3,(ushort)(bVar59 >> 3)) & 0xffff) << 0xb) >>
                                 8);
                      pbVar28[0x1a] = bVar75 >> 3 | (byte)iVar9;
                      pbVar28[0x1b] =
                           (byte)((uint)iVar9 >> 8) | (byte)(((uint)(bVar60 >> 3) << 0xb) >> 8);
                      pbVar28[0x1c] = bVar76 >> 3 | (byte)iVar81;
                      pbVar28[0x1d] =
                           (byte)((uint)iVar81 >> 8) | (byte)(((uint)(bVar61 >> 3) << 0xb) >> 8);
                      pbVar28[0x1e] = bVar77 >> 3 | (byte)iVar82;
                      pbVar28[0x1f] =
                           (byte)((uint)iVar82 >> 8) | (byte)(((uint)(bVar62 >> 3) << 0xb) >> 8);
                      pbVar28 = (byte *)(pbVar28 + 0x20);
                    } while (uVar34 != 0);
                    uVar32 = (uint)uVar41;
                    if (uVar1 == uVar41) goto LAB_008680e4;
                  }
                  do {
                    bVar47 = *__src;
                    bVar48 = __src[1];
                    pbVar28 = (byte *)(__src + 2);
                    uVar32 = uVar32 + 1;
                    __src = (byte *)(__src + 3);
                    *__dest = *pbVar28 >> 3 | (bVar48 >> 2) << 5;
                    __dest[1] = bVar47 & 0xf8 | (byte)(((uint)bVar48 << 3) >> 8);
                    __dest = (byte *)(__dest + 2);
                  } while (uVar32 < uVar40);
                }
LAB_008680e4:
                uVar44 = uVar44 + 1;
                uVar45 = (ulong)((int)uVar45 + 3);
                uVar39 = uVar39 + param_6;
              } while (uVar44 < uVar31);
            }
            uVar42 = uVar42 + 4;
            iVar37 = iVar37 + 1;
            uVar30 = uVar30 + param_5 * 4;
            uVar38 = uVar4;
          } while (uVar42 < uVar2);
        }
        uVar46 = uVar46 + 4;
        iVar35 = iVar35 + 1;
        local_134 = local_134 + param_6 * 4;
      } while (uVar46 < uVar3);
    }
    uVar29 = 0;
  }
  else {
    uVar29 = 0xffffffff;
  }
  if (*(long *)(lVar5 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar29;
}


static lift_fn_register lift_reg_etc1_decode_image(0x767ea4UL, (void *)static_cast<unsigned long (*)(long, long, uint, int, uint, int)>(&etc1_decode_image));
