#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_do_strip_channel @ 0x96f6e0

void lift_c_png_do_strip_channel(long param_1,undefined8 *param_2,int param_3) LIFT_C_LABEL("png_do_strip_channel");
void lift_c_png_do_strip_channel(long param_1,undefined8 *param_2,int param_3)

{
  bool bVar1;
  ulong uVar2;
  undefined8 *puVar3;
  undefined8 *puVar17;
  undefined8 *puVar16;
  undefined8 *puVar15;
  undefined1 *puVar14;
  undefined1 *puVar13;
  undefined1 *puVar12;
  undefined1 *puVar11;
  undefined1 *puVar10;
  undefined1 *puVar9;
  undefined1 *puVar8;
  undefined1 *puVar7;
  undefined1 *puVar6;
  undefined1 *puVar5;
  undefined1 *puVar4;
  undefined8 *puVar18;
  undefined8 *puVar19;
  undefined8 *puVar20;
  ulong uVar21;
  undefined8 *puVar22;
  undefined8 *puVar23;
  ulong uVar24;
  undefined1 *puVar25;
  undefined1 uVar26;
  undefined1 uVar27;
  undefined1 uVar28;
  undefined1 uVar29;
  undefined1 uVar30;
  undefined1 uVar31;
  undefined1 uVar32;
  undefined1 uVar33;
  undefined1 uVar34;
  undefined1 uVar35;
  undefined1 uVar36;
  undefined1 uVar37;
  undefined1 uVar38;
  undefined1 uVar39;
  undefined1 uVar40;
  undefined1 uVar41;
  undefined1 uVar42;
  undefined1 uVar43;
  undefined1 uVar44;
  undefined1 uVar45;
  undefined1 uVar46;
  undefined1 uVar47;
  undefined1 uVar48;
  undefined1 uVar49;
  undefined1 uVar50;
  undefined1 uVar51;
  undefined1 uVar52;
  undefined1 uVar53;
  undefined1 uVar54;
  undefined1 uVar55;
  undefined1 uVar56;
  undefined1 uVar57;
  undefined1 uVar58;
  undefined1 uVar59;
  undefined1 uVar60;
  undefined1 uVar61;
  undefined1 uVar62;
  undefined1 uVar63;
  undefined1 uVar64;
  undefined1 uVar65;
  undefined1 uVar66;
  undefined1 uVar67;
  undefined1 uVar68;
  undefined1 uVar69;
  undefined1 uVar70;
  undefined1 uVar71;
  undefined1 uVar72;
  undefined1 uVar73;
  undefined8 local_80;
  undefined8 uStack_78;
  
  puVar3 = (undefined8 *)((long)param_2 + *(long *)(param_1 + 8));
  if (*(char *)(param_1 + 0x12) != '\x02') {
    if (*(char *)(param_1 + 0x12) != '\x04') {
      return;
    }
    if (*(char *)(param_1 + 0x11) == '\b') {
      if (param_3 == 0) {
        puVar19 = (undefined8 *)((long)param_2 + 4);
        puVar22 = (undefined8 *)((long)param_2 + 3);
      }
      else {
        puVar19 = (undefined8 *)((long)param_2 + 1);
        puVar22 = (undefined8 *)(param_2);
      }
      if ((void *)puVar19 < (void *)puVar3) {
        puVar18 = (undefined8 *)((long)puVar19 + 4);
        puVar25 = (undefined1 *)((long)puVar3 + (3 - (long)puVar18));
        uVar24 = (ulong)puVar25 >> 2;
        uVar2 = uVar24 + 1;
        puVar23 = (undefined8 *)((long)puVar22 + uVar2 * 3);
        if (((void *)puVar19 < (void *)puVar23 && (void *)puVar22 < (undefined8 *)((long)puVar19 + uVar2 * 4)) ||
           (uVar2 < 0x10)) {
          do {
            *(undefined1 *)puVar22 = *(undefined1 *)puVar19;
            *(undefined1 *)((long)puVar22 + 1) = *(undefined1 *)((long)puVar19 + 1);
            *(undefined1 *)((long)puVar22 + 2) = *(undefined1 *)((long)puVar19 + 2);
            bVar1 = (void *)puVar18 < (void *)puVar3;
            puVar22 = (undefined8 *)((long)puVar22 + 3);
            puVar19 = (undefined8 *)(puVar18);
            puVar18 = (undefined8 *)((long)puVar18 + 4);
          } while (bVar1);
        }
        else {
          uVar24 = (uVar24 - 0x10 >> 4) + 1;
          puVar20 = (undefined8 *)(puVar19);
          if ((undefined1 *)0x3f < (void *)puVar25) {
            uVar21 = 0;
            puVar18 = (undefined8 *)(puVar22);
            do {
              uVar26 = *(undefined1 *)puVar20;
              uVar42 = *(undefined1 *)((long)puVar20 + 1);
              uVar58 = *(undefined1 *)((long)puVar20 + 2);
              uVar27 = *(undefined1 *)((long)puVar20 + 4);
              uVar43 = *(undefined1 *)((long)puVar20 + 5);
              uVar59 = *(undefined1 *)((long)puVar20 + 6);
              uVar28 = *(undefined1 *)(puVar20 + 1);
              uVar44 = *(undefined1 *)((long)puVar20 + 9);
              uVar60 = *(undefined1 *)((long)puVar20 + 10);
              uVar29 = *(undefined1 *)((long)puVar20 + 0xc);
              uVar45 = *(undefined1 *)((long)puVar20 + 0xd);
              uVar61 = *(undefined1 *)((long)puVar20 + 0xe);
              uVar30 = *(undefined1 *)(puVar20 + 2);
              uVar46 = *(undefined1 *)((long)puVar20 + 0x11);
              uVar62 = *(undefined1 *)((long)puVar20 + 0x12);
              uVar31 = *(undefined1 *)((long)puVar20 + 0x14);
              uVar47 = *(undefined1 *)((long)puVar20 + 0x15);
              uVar63 = *(undefined1 *)((long)puVar20 + 0x16);
              uVar32 = *(undefined1 *)(puVar20 + 3);
              uVar48 = *(undefined1 *)((long)puVar20 + 0x19);
              uVar64 = *(undefined1 *)((long)puVar20 + 0x1a);
              uVar33 = *(undefined1 *)((long)puVar20 + 0x1c);
              uVar49 = *(undefined1 *)((long)puVar20 + 0x1d);
              uVar65 = *(undefined1 *)((long)puVar20 + 0x1e);
              uVar34 = *(undefined1 *)(puVar20 + 4);
              uVar50 = *(undefined1 *)((long)puVar20 + 0x21);
              uVar66 = *(undefined1 *)((long)puVar20 + 0x22);
              uVar35 = *(undefined1 *)((long)puVar20 + 0x24);
              uVar51 = *(undefined1 *)((long)puVar20 + 0x25);
              uVar67 = *(undefined1 *)((long)puVar20 + 0x26);
              uVar36 = *(undefined1 *)(puVar20 + 5);
              uVar52 = *(undefined1 *)((long)puVar20 + 0x29);
              uVar68 = *(undefined1 *)((long)puVar20 + 0x2a);
              uVar37 = *(undefined1 *)((long)puVar20 + 0x2c);
              uVar53 = *(undefined1 *)((long)puVar20 + 0x2d);
              uVar69 = *(undefined1 *)((long)puVar20 + 0x2e);
              uVar38 = *(undefined1 *)(puVar20 + 6);
              uVar54 = *(undefined1 *)((long)puVar20 + 0x31);
              uVar70 = *(undefined1 *)((long)puVar20 + 0x32);
              uVar39 = *(undefined1 *)((long)puVar20 + 0x34);
              uVar55 = *(undefined1 *)((long)puVar20 + 0x35);
              uVar71 = *(undefined1 *)((long)puVar20 + 0x36);
              uVar40 = *(undefined1 *)(puVar20 + 7);
              uVar56 = *(undefined1 *)((long)puVar20 + 0x39);
              uVar72 = *(undefined1 *)((long)puVar20 + 0x3a);
              uVar41 = *(undefined1 *)((long)puVar20 + 0x3c);
              uVar57 = *(undefined1 *)((long)puVar20 + 0x3d);
              uVar73 = *(undefined1 *)((long)puVar20 + 0x3e);
              puVar20 = (undefined8 *)(puVar20 + 8);
              uVar21 = uVar21 + 1;
              *(undefined1 *)puVar18 = uVar26;
              *(undefined1 *)((long)puVar18 + 1) = uVar42;
              *(undefined1 *)((long)puVar18 + 2) = uVar58;
              *(undefined1 *)((long)puVar18 + 3) = uVar27;
              *(undefined1 *)((long)puVar18 + 4) = uVar43;
              *(undefined1 *)((long)puVar18 + 5) = uVar59;
              *(undefined1 *)((long)puVar18 + 6) = uVar28;
              *(undefined1 *)((long)puVar18 + 7) = uVar44;
              *(undefined1 *)(puVar18 + 1) = uVar60;
              *(undefined1 *)((long)puVar18 + 9) = uVar29;
              *(undefined1 *)((long)puVar18 + 10) = uVar45;
              *(undefined1 *)((long)puVar18 + 0xb) = uVar61;
              *(undefined1 *)((long)puVar18 + 0xc) = uVar30;
              *(undefined1 *)((long)puVar18 + 0xd) = uVar46;
              *(undefined1 *)((long)puVar18 + 0xe) = uVar62;
              *(undefined1 *)((long)puVar18 + 0xf) = uVar31;
              *(undefined1 *)(puVar18 + 2) = uVar47;
              *(undefined1 *)((long)puVar18 + 0x11) = uVar63;
              *(undefined1 *)((long)puVar18 + 0x12) = uVar32;
              *(undefined1 *)((long)puVar18 + 0x13) = uVar48;
              *(undefined1 *)((long)puVar18 + 0x14) = uVar64;
              *(undefined1 *)((long)puVar18 + 0x15) = uVar33;
              *(undefined1 *)((long)puVar18 + 0x16) = uVar49;
              *(undefined1 *)((long)puVar18 + 0x17) = uVar65;
              *(undefined1 *)(puVar18 + 3) = uVar34;
              *(undefined1 *)((long)puVar18 + 0x19) = uVar50;
              *(undefined1 *)((long)puVar18 + 0x1a) = uVar66;
              *(undefined1 *)((long)puVar18 + 0x1b) = uVar35;
              *(undefined1 *)((long)puVar18 + 0x1c) = uVar51;
              *(undefined1 *)((long)puVar18 + 0x1d) = uVar67;
              *(undefined1 *)((long)puVar18 + 0x1e) = uVar36;
              *(undefined1 *)((long)puVar18 + 0x1f) = uVar52;
              *(undefined1 *)(puVar18 + 4) = uVar68;
              *(undefined1 *)((long)puVar18 + 0x21) = uVar37;
              *(undefined1 *)((long)puVar18 + 0x22) = uVar53;
              *(undefined1 *)((long)puVar18 + 0x23) = uVar69;
              *(undefined1 *)((long)puVar18 + 0x24) = uVar38;
              *(undefined1 *)((long)puVar18 + 0x25) = uVar54;
              *(undefined1 *)((long)puVar18 + 0x26) = uVar70;
              *(undefined1 *)((long)puVar18 + 0x27) = uVar39;
              *(undefined1 *)(puVar18 + 5) = uVar55;
              *(undefined1 *)((long)puVar18 + 0x29) = uVar71;
              *(undefined1 *)((long)puVar18 + 0x2a) = uVar40;
              *(undefined1 *)((long)puVar18 + 0x2b) = uVar56;
              *(undefined1 *)((long)puVar18 + 0x2c) = uVar72;
              *(undefined1 *)((long)puVar18 + 0x2d) = uVar41;
              *(undefined1 *)((long)puVar18 + 0x2e) = uVar57;
              *(undefined1 *)((long)puVar18 + 0x2f) = uVar73;
              puVar18 = (undefined8 *)(puVar18 + 6);
            } while (uVar21 < uVar24);
            if (uVar2 == uVar24 * 0x10) goto LAB_0096f9ac;
            puVar22 = (undefined8 *)(puVar22 + uVar24 * 6);
            puVar20 = (undefined8 *)(puVar19 + uVar24 * 8);
            puVar18 = (undefined8 *)((long)(puVar19 + uVar24 * 8) + 4);
          }
          do {
            *(undefined1 *)puVar22 = *(undefined1 *)puVar20;
            *(undefined1 *)((long)puVar22 + 1) = *(undefined1 *)((long)puVar20 + 1);
            *(undefined1 *)((long)puVar22 + 2) = *(undefined1 *)((long)puVar20 + 2);
            bVar1 = (void *)puVar18 < (void *)puVar3;
            puVar22 = (undefined8 *)((long)puVar22 + 3);
            puVar20 = (undefined8 *)(puVar18);
            puVar18 = (undefined8 *)((long)puVar18 + 4);
          } while (bVar1);
        }
      }
      else {
        puVar23 = (undefined8 *)(puVar22);
      }
LAB_0096f9ac:
      *(undefined1 *)(param_1 + 0x13) = 0x18;
    }
    else {
      if (*(char *)(param_1 + 0x11) != '\x10') {
        return;
      }
      if (param_3 == 0) {
        puVar19 = (undefined8 *)(param_2 + 1);
        puVar23 = (undefined8 *)((long)param_2 + 6);
      }
      else {
        puVar19 = (undefined8 *)((long)param_2 + 2);
        puVar23 = (undefined8 *)(param_2);
      }
      if ((void *)puVar19 < (void *)puVar3) {
        puVar22 = (undefined8 *)(puVar19);
        puVar18 = (undefined8 *)(puVar23);
        do {
          puVar20 = (undefined8 *)(puVar22 + 1);
          *(undefined1 *)puVar18 = *(undefined1 *)puVar22;
          *(undefined1 *)((long)puVar18 + 1) = *(undefined1 *)((long)puVar22 + 1);
          *(undefined1 *)((long)puVar18 + 2) = *(undefined1 *)((long)puVar22 + 2);
          *(undefined1 *)((long)puVar18 + 3) = *(undefined1 *)((long)puVar22 + 3);
          *(undefined1 *)((long)puVar18 + 4) = *(undefined1 *)((long)puVar22 + 4);
          *(undefined1 *)((long)puVar18 + 5) = *(undefined1 *)((long)puVar22 + 5);
          puVar22 = (undefined8 *)(puVar20);
          puVar18 = (undefined8 *)((long)puVar18 + 6);
        } while ((void *)puVar20 < (void *)puVar3);
        puVar23 = (undefined8 *)
                  ((long)puVar23 + (((ulong)(~(ulong)puVar19 + (long)puVar3) >> 3) + 1) * 6);
      }
      *(undefined1 *)(param_1 + 0x13) = 0x30;
    }
    *(undefined1 *)(param_1 + 0x12) = 3;
    if (*(char *)(param_1 + 0x10) == '\x06') {
      *(undefined1 *)(param_1 + 0x10) = 2;
    }
    goto LAB_0096faac;
  }
  if (*(char *)(param_1 + 0x11) == '\b') {
    if (param_3 == 0) {
      puVar19 = (undefined8 *)((long)param_2 + 2);
      puVar22 = (undefined8 *)((long)param_2 + 1);
    }
    else {
      puVar19 = (undefined8 *)((long)param_2 + 1);
      puVar22 = (undefined8 *)(param_2);
    }
    if ((void *)puVar19 < (void *)puVar3) {
      puVar18 = (undefined8 *)((long)puVar19 + 2);
      puVar25 = (undefined1 *)((long)puVar3 + (1 - (long)puVar18));
      uVar24 = (ulong)puVar25 >> 1;
      uVar2 = uVar24 + 1;
      puVar23 = (undefined8 *)((long)puVar22 + uVar2);
      if (((void *)puVar22 < (undefined8 *)((long)puVar19 + uVar2 * 2) && (void *)puVar19 < (void *)puVar23) ||
         (uVar2 < 0x10)) {
        do {
          puVar25 = (undefined1 *)((long)puVar22 + 1);
          *(undefined1 *)puVar22 = *(undefined1 *)puVar19;
          puVar19 = (undefined8 *)((long)puVar18 + 2);
          if ((void *)puVar3 <= (void *)puVar18) break;
          puVar22 = (undefined8 *)((long)puVar22 + 2);
          *puVar25 = *(undefined1 *)puVar18;
          puVar18 = (undefined8 *)((long)puVar18 + 4);
        } while ((void *)puVar19 < (void *)puVar3);
      }
      else {
        uVar24 = (uVar24 - 0x10 >> 4) + 1;
        if ((undefined1 *)0x1f < (void *)puVar25) {
          uVar21 = 0;
          puVar18 = (undefined8 *)(puVar22);
          puVar20 = (undefined8 *)(puVar19);
          do {
            uVar26 = *(undefined1 *)puVar20;
            puVar25 = (undefined1 *)((long)puVar20 + 2);
            puVar4 = (undefined1 *)((long)puVar20 + 4);
            puVar5 = (undefined1 *)((long)puVar20 + 6);
            puVar15 = (undefined8 *)(puVar20 + 1);
            puVar6 = (undefined1 *)((long)puVar20 + 10);
            puVar7 = (undefined1 *)((long)puVar20 + 0xc);
            puVar8 = (undefined1 *)((long)puVar20 + 0xe);
            puVar16 = (undefined8 *)(puVar20 + 2);
            puVar9 = (undefined1 *)((long)puVar20 + 0x12);
            puVar10 = (undefined1 *)((long)puVar20 + 0x14);
            puVar11 = (undefined1 *)((long)puVar20 + 0x16);
            puVar17 = (undefined8 *)(puVar20 + 3);
            puVar12 = (undefined1 *)((long)puVar20 + 0x1a);
            puVar13 = (undefined1 *)((long)puVar20 + 0x1c);
            puVar14 = (undefined1 *)((long)puVar20 + 0x1e);
            puVar20 = (undefined8 *)(puVar20 + 4);
            uVar21 = uVar21 + 1;
            local_80 = CONCAT17(*puVar8,CONCAT16(*puVar7,CONCAT15(*puVar6,CONCAT14(*(undefined1 *)
                                                                                    puVar15,CONCAT13
                                                  (*puVar5,CONCAT12(*puVar4,CONCAT11(*puVar25,uVar26
                                                                                    )))))));
            uStack_78 = CONCAT17(*puVar14,CONCAT16(*puVar13,CONCAT15(*puVar12,CONCAT14(*(undefined1
                                                                                         *)puVar17,
                                                                                       CONCAT13(*
                                                  puVar11,CONCAT12(*puVar10,CONCAT11(*puVar9,*(
                                                  undefined1 *)puVar16)))))));
            puVar18[1] = (undefined8)(uStack_78);
            *puVar18 = (undefined8)(local_80);
            puVar18 = (undefined8 *)(puVar18 + 2);
          } while (uVar21 < uVar24);
          if (uVar24 * 0x10 == uVar2) goto LAB_0096fa90;
          puVar18 = (undefined8 *)((long)(puVar19 + uVar24 * 4) + 2);
          puVar19 = (undefined8 *)(puVar19 + uVar24 * 4);
          puVar22 = (undefined8 *)(puVar22 + uVar24 * 2);
        }
        do {
          puVar20 = (undefined8 *)(puVar18);
          *(undefined1 *)puVar22 = *(undefined1 *)puVar19;
          puVar18 = (undefined8 *)((long)puVar20 + 2);
          puVar19 = (undefined8 *)(puVar20);
          puVar22 = (undefined8 *)((long)puVar22 + 1);
        } while ((void *)puVar20 < (void *)puVar3);
      }
    }
    else {
      puVar23 = (undefined8 *)(puVar22);
    }
LAB_0096fa90:
    *(undefined1 *)(param_1 + 0x13) = 8;
  }
  else {
    if (*(char *)(param_1 + 0x11) != '\x10') {
      return;
    }
    if (param_3 == 0) {
      puVar19 = (undefined8 *)((long)param_2 + 4);
      puVar22 = (undefined8 *)((long)param_2 + 2);
    }
    else {
      puVar19 = (undefined8 *)((long)param_2 + 2);
      puVar22 = (undefined8 *)(param_2);
    }
    if ((void *)puVar19 < (void *)puVar3) {
      puVar18 = (undefined8 *)((long)puVar19 + 4);
      puVar25 = (undefined1 *)((long)puVar3 + (3 - (long)puVar18));
      uVar24 = (ulong)puVar25 >> 2;
      uVar2 = uVar24 + 1;
      puVar23 = (undefined8 *)((long)puVar22 + uVar2 * 2);
      if (((void *)puVar19 < (void *)puVar23 && (void *)puVar22 < (undefined8 *)((long)puVar19 + uVar2 * 4)) ||
         (uVar2 < 0x10)) {
        do {
          *(undefined1 *)puVar22 = *(undefined1 *)puVar19;
          *(undefined1 *)((long)puVar22 + 1) = *(undefined1 *)((long)puVar19 + 1);
          puVar19 = (undefined8 *)((long)puVar18 + 4);
          if ((void *)puVar3 <= (void *)puVar18) break;
          *(undefined1 *)((long)puVar22 + 2) = *(undefined1 *)puVar18;
          *(undefined1 *)((long)puVar22 + 3) = *(undefined1 *)((long)puVar18 + 1);
          puVar18 = (undefined8 *)(puVar18 + 1);
          puVar22 = (undefined8 *)((long)puVar22 + 4);
        } while ((void *)puVar19 < (void *)puVar3);
      }
      else {
        uVar24 = (uVar24 - 0x10 >> 4) + 1;
        if ((undefined1 *)0x3f < (void *)puVar25) {
          uVar21 = 0;
          puVar18 = (undefined8 *)(puVar22);
          puVar20 = (undefined8 *)(puVar19);
          do {
            uVar26 = *(undefined1 *)puVar20;
            uVar42 = *(undefined1 *)((long)puVar20 + 1);
            uVar27 = *(undefined1 *)((long)puVar20 + 4);
            uVar43 = *(undefined1 *)((long)puVar20 + 5);
            uVar28 = *(undefined1 *)(puVar20 + 1);
            uVar44 = *(undefined1 *)((long)puVar20 + 9);
            uVar29 = *(undefined1 *)((long)puVar20 + 0xc);
            uVar45 = *(undefined1 *)((long)puVar20 + 0xd);
            uVar30 = *(undefined1 *)(puVar20 + 2);
            uVar46 = *(undefined1 *)((long)puVar20 + 0x11);
            uVar31 = *(undefined1 *)((long)puVar20 + 0x14);
            uVar47 = *(undefined1 *)((long)puVar20 + 0x15);
            uVar32 = *(undefined1 *)(puVar20 + 3);
            uVar48 = *(undefined1 *)((long)puVar20 + 0x19);
            uVar33 = *(undefined1 *)((long)puVar20 + 0x1c);
            uVar49 = *(undefined1 *)((long)puVar20 + 0x1d);
            uVar34 = *(undefined1 *)(puVar20 + 4);
            uVar50 = *(undefined1 *)((long)puVar20 + 0x21);
            uVar35 = *(undefined1 *)((long)puVar20 + 0x24);
            uVar51 = *(undefined1 *)((long)puVar20 + 0x25);
            uVar36 = *(undefined1 *)(puVar20 + 5);
            uVar52 = *(undefined1 *)((long)puVar20 + 0x29);
            uVar37 = *(undefined1 *)((long)puVar20 + 0x2c);
            uVar53 = *(undefined1 *)((long)puVar20 + 0x2d);
            uVar38 = *(undefined1 *)(puVar20 + 6);
            uVar54 = *(undefined1 *)((long)puVar20 + 0x31);
            uVar39 = *(undefined1 *)((long)puVar20 + 0x34);
            uVar55 = *(undefined1 *)((long)puVar20 + 0x35);
            uVar40 = *(undefined1 *)(puVar20 + 7);
            uVar56 = *(undefined1 *)((long)puVar20 + 0x39);
            uVar41 = *(undefined1 *)((long)puVar20 + 0x3c);
            uVar57 = *(undefined1 *)((long)puVar20 + 0x3d);
            puVar20 = (undefined8 *)(puVar20 + 8);
            uVar21 = uVar21 + 1;
            *(undefined1 *)puVar18 = uVar26;
            *(undefined1 *)((long)puVar18 + 1) = uVar42;
            *(undefined1 *)((long)puVar18 + 2) = uVar27;
            *(undefined1 *)((long)puVar18 + 3) = uVar43;
            *(undefined1 *)((long)puVar18 + 4) = uVar28;
            *(undefined1 *)((long)puVar18 + 5) = uVar44;
            *(undefined1 *)((long)puVar18 + 6) = uVar29;
            *(undefined1 *)((long)puVar18 + 7) = uVar45;
            *(undefined1 *)(puVar18 + 1) = uVar30;
            *(undefined1 *)((long)puVar18 + 9) = uVar46;
            *(undefined1 *)((long)puVar18 + 10) = uVar31;
            *(undefined1 *)((long)puVar18 + 0xb) = uVar47;
            *(undefined1 *)((long)puVar18 + 0xc) = uVar32;
            *(undefined1 *)((long)puVar18 + 0xd) = uVar48;
            *(undefined1 *)((long)puVar18 + 0xe) = uVar33;
            *(undefined1 *)((long)puVar18 + 0xf) = uVar49;
            *(undefined1 *)(puVar18 + 2) = uVar34;
            *(undefined1 *)((long)puVar18 + 0x11) = uVar50;
            *(undefined1 *)((long)puVar18 + 0x12) = uVar35;
            *(undefined1 *)((long)puVar18 + 0x13) = uVar51;
            *(undefined1 *)((long)puVar18 + 0x14) = uVar36;
            *(undefined1 *)((long)puVar18 + 0x15) = uVar52;
            *(undefined1 *)((long)puVar18 + 0x16) = uVar37;
            *(undefined1 *)((long)puVar18 + 0x17) = uVar53;
            *(undefined1 *)(puVar18 + 3) = uVar38;
            *(undefined1 *)((long)puVar18 + 0x19) = uVar54;
            *(undefined1 *)((long)puVar18 + 0x1a) = uVar39;
            *(undefined1 *)((long)puVar18 + 0x1b) = uVar55;
            *(undefined1 *)((long)puVar18 + 0x1c) = uVar40;
            *(undefined1 *)((long)puVar18 + 0x1d) = uVar56;
            *(undefined1 *)((long)puVar18 + 0x1e) = uVar41;
            *(undefined1 *)((long)puVar18 + 0x1f) = uVar57;
            puVar18 = (undefined8 *)(puVar18 + 4);
          } while (uVar21 < uVar24);
          if (uVar2 == uVar24 * 0x10) goto LAB_0096f898;
          puVar18 = (undefined8 *)((long)(puVar19 + uVar24 * 8) + 4);
          puVar19 = (undefined8 *)(puVar19 + uVar24 * 8);
          puVar22 = (undefined8 *)(puVar22 + uVar24 * 4);
        }
        do {
          puVar20 = (undefined8 *)(puVar18);
          *(undefined1 *)puVar22 = *(undefined1 *)puVar19;
          *(undefined1 *)((long)puVar22 + 1) = *(undefined1 *)((long)puVar19 + 1);
          puVar18 = (undefined8 *)((long)puVar20 + 4);
          puVar19 = (undefined8 *)(puVar20);
          puVar22 = (undefined8 *)((long)puVar22 + 2);
        } while ((void *)puVar20 < (void *)puVar3);
      }
    }
    else {
      puVar23 = (undefined8 *)(puVar22);
    }
LAB_0096f898:
    *(undefined1 *)(param_1 + 0x13) = 0x10;
  }
  *(undefined1 *)(param_1 + 0x12) = 1;
  if (*(char *)(param_1 + 0x10) == '\x04') {
    *(undefined1 *)(param_1 + 0x10) = 0;
  }
LAB_0096faac:
  *(long *)(param_1 + 8) = (long)puVar23 - (long)param_2;
  return;
}

static lift_fn_register lift_reg_lift_c_png_do_strip_channel_86f6e0(0x86f6e0UL, (void *)static_cast<void (*)(long, undefined8 *, int)>(&lift_c_png_do_strip_channel));
