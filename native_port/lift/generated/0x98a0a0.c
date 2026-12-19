#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_00989a64(long *param_1) LIFT_C_LABEL("FUN_00989a64");
extern "C" void FUN_00989c28(long param_1) LIFT_C_LABEL("FUN_00989c28");
// jinit_master_decompress @ 0x98a0a0

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void lift_c_jinit_master_decompress(long *param_1) LIFT_C_LABEL("jinit_master_decompress");
void lift_c_jinit_master_decompress(long *param_1)

{
  char cVar1;
  char cVar2;
  char cVar3;
  char cVar4;
  char cVar5;
  char cVar6;
  char cVar7;
  char cVar8;
  char cVar9;
  char cVar10;
  char cVar11;
  char cVar12;
  char cVar13;
  char cVar14;
  char cVar15;
  char cVar16;
  char cVar17;
  char cVar18;
  char cVar19;
  char cVar20;
  char cVar21;
  char cVar22;
  char cVar23;
  char cVar24;
  char cVar25;
  char cVar26;
  char cVar27;
  char cVar28;
  char cVar29;
  char cVar30;
  char cVar31;
  char cVar32;
  char cVar33;
  char cVar34;
  char cVar35;
  char cVar36;
  char cVar37;
  char cVar38;
  char cVar39;
  char cVar40;
  char cVar41;
  char cVar42;
  char cVar43;
  char cVar44;
  char cVar45;
  char cVar46;
  char cVar47;
  char cVar48;
  char cVar49;
  ulong uVar50;
  ulong uVar51;
  ulong uVar52;
  ulong uVar53;
  ulong uVar54;
  ulong uVar55;
  ulong uVar56;
  ulong uVar57;
  ulong uVar58;
  ulong uVar59;
  ulong uVar60;
  ulong uVar61;
  ulong uVar62;
  ulong uVar63;
  ulong uVar64;
  ulong uVar65;
  ulong uVar66;
  ulong uVar67;
  ulong uVar68;
  ulong uVar69;
  ulong uVar70;
  ulong uVar71;
  ulong uVar72;
  ulong uVar73;
  ulong uVar74;
  ulong uVar75;
  ulong uVar76;
  ulong uVar77;
  ulong uVar78;
  ulong uVar79;
  ulong uVar80;
  ulong uVar81;
  ulong uVar82;
  ulong uVar83;
  ulong uVar84;
  ulong uVar85;
  ulong uVar86;
  ulong uVar87;
  ulong uVar88;
  ulong uVar89;
  ulong uVar90;
  ulong uVar91;
  ulong uVar92;
  ulong uVar93;
  ulong uVar94;
  ulong uVar95;
  ulong uVar96;
  undefined8 uVar97;
  undefined8 uVar98;
  undefined8 uVar99;
  undefined8 uVar100;
  undefined8 uVar101;
  undefined8 uVar102;
  undefined8 uVar103;
  undefined8 uVar104;
  undefined8 uVar105;
  undefined8 uVar106;
  bool bVar107;
  int iVar108;
  uint uVar109;
  undefined8 *puVar110;
  void *__s;
  long lVar111;
  uint uVar112;
  undefined4 uVar113;
  undefined8 *puVar114;
  int iVar115;
  long lVar116;
  ulong uVar117;
  int iVar118;
  int iVar119;
  
  puVar110 = (undefined8 *)lift_icall((void *)(param_1[1]), param_1,1,0x30);
  param_1[0x48] = (long)puVar110;
  lVar111 = param_1[0x25];
  *puVar110 = (undefined8)(lift_code_addr((const void *)FUN_00989a64));
  puVar110[1] = (undefined8)(lift_code_addr((const void *)FUN_00989c28));
  *(undefined4 *)(puVar110 + 2) = 0;
  if ((int)lVar111 != 8) {
    lVar116 = *param_1;
    *(int *)(lVar116 + 0x2c) = (int)lVar111;
    *(undefined4 *)(lVar116 + 0x28) = 0x10;
    lift_icall((void *)(*param_1), param_1);
  }
  jpeg_calc_output_dimensions(param_1);
  __s = (void *)lift_icall((void *)(param_1[1]), param_1,1,0x500);
  memset(__s,0,0x200);
  lVar111 = (long)__s + 0x200;
  param_1[0x37] = lVar111;
  uVar109 = (uint)-lVar111 & 0xf;
  if ((-lVar111 & 0xfU) == 0) {
    uVar112 = 0;
    uVar117 = 0;
    iVar115 = 0x100;
    iVar108 = 0x100;
    iVar119 = 0x10;
    iVar118 = 0x100;
  }
  else {
    *(undefined1 *)((long)__s + 0x200) = 0;
    uVar112 = uVar109;
    if (uVar109 == 1) {
      iVar115 = 0xff;
    }
    else {
      *(undefined1 *)((long)__s + 0x201) = 1;
      if (uVar109 == 2) {
        iVar115 = 0xfe;
      }
      else {
        *(undefined1 *)((long)__s + 0x202) = 2;
        if (uVar109 == 3) {
          iVar115 = 0xfd;
        }
        else {
          *(undefined1 *)((long)__s + 0x203) = 3;
          if (uVar109 == 4) {
            iVar115 = 0xfc;
          }
          else {
            *(undefined1 *)((long)__s + 0x204) = 4;
            if (uVar109 == 5) {
              iVar115 = 0xfb;
            }
            else {
              *(undefined1 *)((long)__s + 0x205) = 5;
              if (uVar109 == 6) {
                iVar115 = 0xfa;
              }
              else {
                *(undefined1 *)((long)__s + 0x206) = 6;
                if (uVar109 == 7) {
                  iVar115 = 0xf9;
                }
                else {
                  *(undefined1 *)((long)__s + 0x207) = 7;
                  if (uVar109 == 8) {
                    iVar115 = 0xf8;
                  }
                  else {
                    *(undefined1 *)((long)__s + 0x208) = 8;
                    if (uVar109 == 9) {
                      iVar115 = 0xf7;
                      uVar112 = 9;
                    }
                    else {
                      *(undefined1 *)((long)__s + 0x209) = 9;
                      if (uVar109 == 10) {
                        iVar115 = 0xf6;
                      }
                      else {
                        *(undefined1 *)((long)__s + 0x20a) = 10;
                        if (uVar109 == 0xb) {
                          iVar115 = 0xf5;
                        }
                        else {
                          *(undefined1 *)((long)__s + 0x20b) = 0xb;
                          if (uVar109 == 0xc) {
                            iVar115 = 0xf4;
                          }
                          else {
                            *(undefined1 *)((long)__s + 0x20c) = 0xc;
                            if (uVar109 == 0xd) {
                              iVar115 = 0xf3;
                            }
                            else {
                              *(undefined1 *)((long)__s + 0x20d) = 0xd;
                              if (uVar109 == 0xf) {
                                iVar115 = 0xf1;
                                *(undefined1 *)((long)__s + 0x20e) = 0xe;
                              }
                              else {
                                iVar115 = 0xf2;
                                uVar112 = 0xe;
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    uVar117 = (ulong)uVar109;
    iVar119 = 0xf;
    iVar108 = 0x100 - uVar109;
    iVar118 = 0xf0;
  }
  uVar98 = (decltype(uVar98))lift_load(&_UNK_0098ad98, 0, 8);
  uVar97 = (decltype(uVar97))lift_load(&_DAT_0098ad90, 0, 8);
  puVar114 = (undefined8 *)((long)__s + uVar117 + 0x200);
  cVar32 = (char)uVar112;
  cVar9 = *(char *)_DAT_0098acf0;
  uVar51 = *(ulong *)_DAT_0098acf0 >> 0x20;
  cVar1 = *(char *)_UNK_0098acf8;
  uVar117 = *(ulong *)_UNK_0098acf8 >> 0x20;
  cVar10 = *(char *)_DAT_0098ad00;
  uVar52 = *(ulong *)_DAT_0098ad00 >> 0x20;
  cVar2 = *(char *)_UNK_0098ad08;
  uVar50 = *(ulong *)_UNK_0098ad08 >> 0x20;
  cVar11 = *(char *)_DAT_0098ad30;
  uVar55 = *(ulong *)_DAT_0098ad30 >> 0x20;
  cVar3 = *(char *)_UNK_0098ad38;
  uVar53 = *(ulong *)_UNK_0098ad38 >> 0x20;
  cVar15 = *(char *)_DAT_0098ad70;
  uVar63 = *(ulong *)_DAT_0098ad70 >> 0x20;
  cVar7 = *(char *)_UNK_0098ad78;
  uVar61 = *(ulong *)_UNK_0098ad78 >> 0x20;
  cVar12 = *(char *)_DAT_0098ad40;
  uVar56 = *(ulong *)_DAT_0098ad40 >> 0x20;
  cVar4 = *(char *)_UNK_0098ad48;
  uVar54 = *(ulong *)_UNK_0098ad48 >> 0x20;
  cVar16 = *(char *)_DAT_0098ad80;
  uVar64 = *(ulong *)_DAT_0098ad80 >> 0x20;
  cVar8 = *(char *)_UNK_0098ad88;
  uVar62 = *(ulong *)_UNK_0098ad88 >> 0x20;
  cVar13 = *(char *)_DAT_0098ad50;
  uVar59 = *(ulong *)_DAT_0098ad50 >> 0x20;
  cVar5 = *(char *)_UNK_0098ad58;
  uVar57 = *(ulong *)_UNK_0098ad58 >> 0x20;
  cVar14 = *(char *)_DAT_0098ad60;
  uVar60 = *(ulong *)_DAT_0098ad60 >> 0x20;
  cVar6 = *(char *)_UNK_0098ad68;
  uVar58 = *(ulong *)_UNK_0098ad68 >> 0x20;
  puVar114[1] = CONCAT17(cVar32 + (char)(*(ulong *)_UNK_0098ad28 >> 0x20),
                         CONCAT16(cVar32 + *(char *)_UNK_0098ad28,
                                  CONCAT15(cVar32 + (char)(*(ulong *)_DAT_0098ad20 >> 0x20),
                                           CONCAT14(cVar32 + *(char *)_DAT_0098ad20,
                                                    CONCAT13(cVar32 + (char)(*(ulong *)_UNK_0098ad18 >>
                                                                            0x20),
                                                             CONCAT12(cVar32 + *(char *)_UNK_0098ad18,
                                                                      CONCAT11(cVar32 + (char)((
                                                  ulong)_DAT_0098ad10 >> 0x20),
                                                  cVar32 + *(char *)_DAT_0098ad10)))))));
  *puVar114 = CONCAT17(cVar32 + (char)uVar50,
                       CONCAT16(cVar32 + cVar2,
                                CONCAT15(cVar32 + (char)uVar52,
                                         CONCAT14(cVar32 + cVar10,
                                                  CONCAT13(cVar32 + (char)uVar117,
                                                           CONCAT12(cVar32 + cVar1,
                                                                    CONCAT11(cVar32 + (char)uVar51,
                                                                             cVar32 + cVar9)))))));
  uVar104 = (decltype(uVar104))lift_load(&_UNK_0098ade8, 0, 8);
  uVar103 = (decltype(uVar103))lift_load(&_DAT_0098ade0, 0, 8);
  uVar102 = (decltype(uVar102))lift_load(&_UNK_0098add8, 0, 8);
  uVar101 = (decltype(uVar101))lift_load(&_DAT_0098add0, 0, 8);
  uVar100 = (decltype(uVar100))lift_load(&_UNK_0098adc8, 0, 8);
  uVar99 = (decltype(uVar99))lift_load(&_DAT_0098adc0, 0, 8);
  cVar17 = *(char *)_DAT_0098ada0;
  uVar50 = *(ulong *)_DAT_0098ada0 >> 0x20;
  cVar9 = *(char *)_UNK_0098ada8;
  uVar117 = *(ulong *)_UNK_0098ada8 >> 0x20;
  cVar1 = *(char *)_DAT_0098adb0;
  uVar51 = *(ulong *)_DAT_0098adb0 >> 0x20;
  cVar2 = *(char *)_UNK_0098adb8;
  uVar52 = *(ulong *)_UNK_0098adb8 >> 0x20;
  puVar114[3] = CONCAT17(cVar32 + (char)uVar58,
                         CONCAT16(cVar32 + cVar6,
                                  CONCAT15(cVar32 + (char)uVar60,
                                           CONCAT14(cVar32 + cVar14,
                                                    CONCAT13(cVar32 + (char)uVar57,
                                                             CONCAT12(cVar32 + cVar5,
                                                                      CONCAT11(cVar32 + (char)uVar59
                                                                               ,cVar32 + cVar13)))))
                                 ));
  puVar114[2] = CONCAT17(cVar32 + (char)uVar54,
                         CONCAT16(cVar32 + cVar4,
                                  CONCAT15(cVar32 + (char)uVar56,
                                           CONCAT14(cVar32 + cVar12,
                                                    CONCAT13(cVar32 + (char)uVar53,
                                                             CONCAT12(cVar32 + cVar3,
                                                                      CONCAT11(cVar32 + (char)uVar55
                                                                               ,cVar32 + cVar11)))))
                                 ));
  uVar106 = (decltype(uVar106))lift_load(&_UNK_0098ae58, 0, 8);
  uVar105 = (decltype(uVar105))lift_load(&_DAT_0098ae50, 0, 8);
  cVar3 = *(char *)_DAT_0098adf0;
  uVar53 = *(ulong *)_DAT_0098adf0 >> 0x20;
  cVar4 = *(char *)_UNK_0098adf8;
  uVar54 = *(ulong *)_UNK_0098adf8 >> 0x20;
  cVar13 = *(char *)_DAT_0098ae00;
  uVar56 = *(ulong *)_DAT_0098ae00 >> 0x20;
  cVar5 = *(char *)_UNK_0098ae08;
  uVar55 = *(ulong *)_UNK_0098ae08 >> 0x20;
  cVar14 = *(char *)_DAT_0098ae10;
  uVar59 = *(ulong *)_DAT_0098ae10 >> 0x20;
  cVar6 = *(char *)_UNK_0098ae18;
  uVar57 = *(ulong *)_UNK_0098ae18 >> 0x20;
  cVar18 = *(char *)_DAT_0098ae20;
  uVar60 = *(ulong *)_DAT_0098ae20 >> 0x20;
  cVar10 = *(char *)_UNK_0098ae28;
  uVar58 = *(ulong *)_UNK_0098ae28 >> 0x20;
  cVar20 = *(char *)_DAT_0098ae40;
  uVar68 = *(ulong *)_DAT_0098ae40 >> 0x20;
  cVar12 = *(char *)_UNK_0098ae48;
  uVar66 = *(ulong *)_UNK_0098ae48 >> 0x20;
  cVar19 = *(char *)_DAT_0098ae30;
  uVar67 = *(ulong *)_DAT_0098ae30 >> 0x20;
  cVar11 = *(char *)_UNK_0098ae38;
  uVar65 = *(ulong *)_UNK_0098ae38 >> 0x20;
  puVar114[5] = CONCAT17(cVar32 + (char)uVar117,
                         CONCAT16(cVar32 + cVar9,
                                  CONCAT15(cVar32 + (char)uVar50,
                                           CONCAT14(cVar32 + cVar17,
                                                    CONCAT13(cVar32 + (char)((ulong)uVar98 >> 0x20),
                                                             CONCAT12(cVar32 + (char)uVar98,
                                                                      CONCAT11(cVar32 + (char)((
                                                  ulong)uVar97 >> 0x20),cVar32 + (char)uVar97)))))))
  ;
  puVar114[4] = CONCAT17(cVar32 + (char)uVar62,
                         CONCAT16(cVar32 + cVar8,
                                  CONCAT15(cVar32 + (char)uVar64,
                                           CONCAT14(cVar32 + cVar16,
                                                    CONCAT13(cVar32 + (char)uVar61,
                                                             CONCAT12(cVar32 + cVar7,
                                                                      CONCAT11(cVar32 + (char)uVar63
                                                                               ,cVar32 + cVar15)))))
                                 ));
  uVar98 = (decltype(uVar98))lift_load(&_UNK_0098ae68, 0, 8);
  uVar97 = (decltype(uVar97))lift_load(&_DAT_0098ae60, 0, 8);
  puVar114[7] = CONCAT17(cVar32 + (char)((ulong)uVar104 >> 0x20),
                         CONCAT16(cVar32 + (char)uVar104,
                                  CONCAT15(cVar32 + (char)((ulong)uVar103 >> 0x20),
                                           CONCAT14(cVar32 + (char)uVar103,
                                                    CONCAT13(cVar32 + (char)((ulong)uVar102 >> 0x20)
                                                             ,CONCAT12(cVar32 + (char)uVar102,
                                                                       CONCAT11(cVar32 + (char)((
                                                  ulong)uVar101 >> 0x20),cVar32 + (char)uVar101)))))
                                 ));
  puVar114[6] = CONCAT17(cVar32 + (char)((ulong)uVar100 >> 0x20),
                         CONCAT16(cVar32 + (char)uVar100,
                                  CONCAT15(cVar32 + (char)((ulong)uVar99 >> 0x20),
                                           CONCAT14(cVar32 + (char)uVar99,
                                                    CONCAT13(cVar32 + (char)uVar52,
                                                             CONCAT12(cVar32 + cVar2,
                                                                      CONCAT11(cVar32 + (char)uVar51
                                                                               ,cVar32 + cVar1))))))
                        );
  uVar100 = (decltype(uVar100))lift_load(&_UNK_0098ae78, 0, 8);
  uVar99 = (decltype(uVar99))lift_load(&_DAT_0098ae70, 0, 8);
  puVar114[9] = CONCAT17(cVar32 + (char)uVar58,
                         CONCAT16(cVar32 + cVar10,
                                  CONCAT15(cVar32 + (char)uVar60,
                                           CONCAT14(cVar32 + cVar18,
                                                    CONCAT13(cVar32 + (char)uVar57,
                                                             CONCAT12(cVar32 + cVar6,
                                                                      CONCAT11(cVar32 + (char)uVar59
                                                                               ,cVar32 + cVar14)))))
                                 ));
  puVar114[8] = CONCAT17(cVar32 + (char)uVar55,
                         CONCAT16(cVar32 + cVar5,
                                  CONCAT15(cVar32 + (char)uVar56,
                                           CONCAT14(cVar32 + cVar13,
                                                    CONCAT13(cVar32 + (char)uVar54,
                                                             CONCAT12(cVar32 + cVar4,
                                                                      CONCAT11(cVar32 + (char)uVar53
                                                                               ,cVar32 + cVar3))))))
                        );
  uVar102 = (decltype(uVar102))lift_load(&_UNK_0098ae88, 0, 8);
  uVar101 = (decltype(uVar101))lift_load(&_DAT_0098ae80, 0, 8);
  puVar114[0xb] =
       CONCAT17(cVar32 + (char)((ulong)uVar98 >> 0x20),
                CONCAT16(cVar32 + (char)uVar98,
                         CONCAT15(cVar32 + (char)((ulong)uVar97 >> 0x20),
                                  CONCAT14(cVar32 + (char)uVar97,
                                           CONCAT13(cVar32 + (char)((ulong)uVar106 >> 0x20),
                                                    CONCAT12(cVar32 + (char)uVar106,
                                                             CONCAT11(cVar32 + (char)((ulong)uVar105
                                                                                     >> 0x20),
                                                                      cVar32 + (char)uVar105)))))));
  puVar114[10] = CONCAT17(cVar32 + (char)uVar66,
                          CONCAT16(cVar32 + cVar12,
                                   CONCAT15(cVar32 + (char)uVar68,
                                            CONCAT14(cVar32 + cVar20,
                                                     CONCAT13(cVar32 + (char)uVar65,
                                                              CONCAT12(cVar32 + cVar11,
                                                                       CONCAT11(cVar32 + (char)
                                                  uVar67,cVar32 + cVar19)))))));
  cVar1 = *(char *)_DAT_0098aeb0;
  uVar117 = *(ulong *)_DAT_0098aeb0 >> 0x20;
  cVar2 = *(char *)_UNK_0098aeb8;
  uVar50 = *(ulong *)_UNK_0098aeb8 >> 0x20;
  cVar33 = *(char *)_DAT_0098aec0;
  uVar52 = *(ulong *)_DAT_0098aec0 >> 0x20;
  cVar15 = *(char *)_UNK_0098aec8;
  uVar51 = *(ulong *)_UNK_0098aec8 >> 0x20;
  cVar34 = *(char *)_DAT_0098aed0;
  uVar55 = *(ulong *)_DAT_0098aed0 >> 0x20;
  cVar16 = *(char *)_UNK_0098aed8;
  uVar53 = *(ulong *)_UNK_0098aed8 >> 0x20;
  cVar35 = *(char *)_DAT_0098aee0;
  uVar56 = *(ulong *)_DAT_0098aee0 >> 0x20;
  cVar17 = *(char *)_UNK_0098aee8;
  uVar54 = *(ulong *)_UNK_0098aee8 >> 0x20;
  cVar3 = *(char *)_DAT_0098aef0;
  uVar57 = *(ulong *)_DAT_0098aef0 >> 0x20;
  cVar4 = *(char *)_UNK_0098aef8;
  uVar58 = *(ulong *)_UNK_0098aef8 >> 0x20;
  cVar36 = *(char *)_DAT_0098af00;
  uVar60 = *(ulong *)_DAT_0098af00 >> 0x20;
  cVar18 = *(char *)_UNK_0098af08;
  uVar59 = *(ulong *)_UNK_0098af08 >> 0x20;
  cVar37 = *(char *)_DAT_0098af10;
  uVar63 = *(ulong *)_DAT_0098af10 >> 0x20;
  cVar19 = *(char *)_UNK_0098af18;
  uVar61 = *(ulong *)_UNK_0098af18 >> 0x20;
  cVar38 = *(char *)_DAT_0098af20;
  uVar64 = *(ulong *)_DAT_0098af20 >> 0x20;
  cVar20 = *(char *)_UNK_0098af28;
  uVar62 = *(ulong *)_UNK_0098af28 >> 0x20;
  cVar5 = *(char *)_DAT_0098af30;
  uVar65 = *(ulong *)_DAT_0098af30 >> 0x20;
  cVar6 = *(char *)_UNK_0098af38;
  uVar66 = *(ulong *)_UNK_0098af38 >> 0x20;
  cVar7 = *(char *)_DAT_0098af50;
  uVar69 = *(ulong *)_DAT_0098af50 >> 0x20;
  cVar8 = *(char *)_UNK_0098af58;
  uVar70 = *(ulong *)_UNK_0098af58 >> 0x20;
  cVar40 = *(char *)_DAT_0098af60;
  uVar72 = *(ulong *)_DAT_0098af60 >> 0x20;
  cVar22 = *(char *)_UNK_0098af68;
  uVar71 = *(ulong *)_UNK_0098af68 >> 0x20;
  cVar39 = *(char *)_DAT_0098af40;
  uVar68 = *(ulong *)_DAT_0098af40 >> 0x20;
  cVar21 = *(char *)_UNK_0098af48;
  uVar67 = *(ulong *)_UNK_0098af48 >> 0x20;
  cVar9 = *(char *)_DAT_0098af70;
  uVar73 = *(ulong *)_DAT_0098af70 >> 0x20;
  cVar10 = *(char *)_UNK_0098af78;
  uVar74 = *(ulong *)_UNK_0098af78 >> 0x20;
  cVar42 = *(char *)_DAT_0098afa0;
  uVar80 = *(ulong *)_DAT_0098afa0 >> 0x20;
  cVar24 = *(char *)_UNK_0098afa8;
  uVar79 = *(ulong *)_UNK_0098afa8 >> 0x20;
  cVar41 = *(char *)_DAT_0098af80;
  uVar76 = *(ulong *)_DAT_0098af80 >> 0x20;
  cVar23 = *(char *)_UNK_0098af88;
  uVar75 = *(ulong *)_UNK_0098af88 >> 0x20;
  cVar11 = *(char *)_DAT_0098af90;
  uVar77 = *(ulong *)_DAT_0098af90 >> 0x20;
  cVar12 = *(char *)_UNK_0098af98;
  uVar78 = *(ulong *)_UNK_0098af98 >> 0x20;
  cVar13 = *(char *)_DAT_0098afb0;
  uVar81 = *(ulong *)_DAT_0098afb0 >> 0x20;
  cVar14 = *(char *)_UNK_0098afb8;
  uVar82 = *(ulong *)_UNK_0098afb8 >> 0x20;
  cVar43 = *(char *)_DAT_0098afc0;
  uVar84 = *(ulong *)_DAT_0098afc0 >> 0x20;
  cVar25 = *(char *)_UNK_0098afc8;
  uVar83 = *(ulong *)_UNK_0098afc8 >> 0x20;
  cVar45 = *(char *)_DAT_0098afe0;
  uVar88 = *(ulong *)_DAT_0098afe0 >> 0x20;
  cVar27 = *(char *)_UNK_0098afe8;
  uVar86 = *(ulong *)_UNK_0098afe8 >> 0x20;
  cVar46 = *(char *)_DAT_0098aff0;
  uVar91 = *(ulong *)_DAT_0098aff0 >> 0x20;
  cVar28 = *(char *)_UNK_0098aff8;
  uVar89 = *(ulong *)_UNK_0098aff8 >> 0x20;
  cVar44 = *(char *)_DAT_0098afd0;
  uVar87 = *(ulong *)_DAT_0098afd0 >> 0x20;
  cVar26 = *(char *)_UNK_0098afd8;
  uVar85 = *(ulong *)_UNK_0098afd8 >> 0x20;
  cVar47 = *(char *)_DAT_0098b000;
  uVar92 = *(ulong *)_DAT_0098b000 >> 0x20;
  cVar29 = *(char *)_UNK_0098b008;
  uVar90 = *(ulong *)_UNK_0098b008 >> 0x20;
  cVar48 = *(char *)_DAT_0098b010;
  uVar95 = *(ulong *)_DAT_0098b010 >> 0x20;
  cVar30 = *(char *)_UNK_0098b018;
  uVar93 = *(ulong *)_UNK_0098b018 >> 0x20;
  cVar49 = *(char *)_DAT_0098b020;
  uVar96 = *(ulong *)_DAT_0098b020 >> 0x20;
  cVar31 = *(char *)_UNK_0098b028;
  uVar94 = *(ulong *)_UNK_0098b028 >> 0x20;
  puVar114[0xd] =
       CONCAT17(cVar32 + (char)(*(ulong *)_UNK_0098aea8 >> 0x20),
                CONCAT16(cVar32 + *(char *)_UNK_0098aea8,
                         CONCAT15(cVar32 + (char)(*(ulong *)_DAT_0098aea0 >> 0x20),
                                  CONCAT14(cVar32 + *(char *)_DAT_0098aea0,
                                           CONCAT13(cVar32 + (char)(*(ulong *)_UNK_0098ae98 >> 0x20),
                                                    CONCAT12(cVar32 + *(char *)_UNK_0098ae98,
                                                             CONCAT11(cVar32 + (char)(*(ulong *)_DAT_0098ae90 >> 0x20),
                                                  cVar32 + *(char *)_DAT_0098ae90)))))));
  puVar114[0xc] =
       CONCAT17(cVar32 + (char)((ulong)uVar102 >> 0x20),
                CONCAT16(cVar32 + (char)uVar102,
                         CONCAT15(cVar32 + (char)((ulong)uVar101 >> 0x20),
                                  CONCAT14(cVar32 + (char)uVar101,
                                           CONCAT13(cVar32 + (char)((ulong)uVar100 >> 0x20),
                                                    CONCAT12(cVar32 + (char)uVar100,
                                                             CONCAT11(cVar32 + (char)((ulong)uVar99
                                                                                     >> 0x20),
                                                                      cVar32 + (char)uVar99)))))));
  puVar114[0xf] =
       CONCAT17(cVar32 + (char)uVar54,
                CONCAT16(cVar32 + cVar17,
                         CONCAT15(cVar32 + (char)uVar56,
                                  CONCAT14(cVar32 + cVar35,
                                           CONCAT13(cVar32 + (char)uVar53,
                                                    CONCAT12(cVar32 + cVar16,
                                                             CONCAT11(cVar32 + (char)uVar55,
                                                                      cVar32 + cVar34)))))));
  puVar114[0xe] =
       CONCAT17(cVar32 + (char)uVar51,
                CONCAT16(cVar32 + cVar15,
                         CONCAT15(cVar32 + (char)uVar52,
                                  CONCAT14(cVar32 + cVar33,
                                           CONCAT13(cVar32 + (char)uVar50,
                                                    CONCAT12(cVar32 + cVar2,
                                                             CONCAT11(cVar32 + (char)uVar117,
                                                                      cVar32 + cVar1)))))));
  puVar114[0x11] =
       CONCAT17(cVar32 + (char)uVar62,
                CONCAT16(cVar32 + cVar20,
                         CONCAT15(cVar32 + (char)uVar64,
                                  CONCAT14(cVar32 + cVar38,
                                           CONCAT13(cVar32 + (char)uVar61,
                                                    CONCAT12(cVar32 + cVar19,
                                                             CONCAT11(cVar32 + (char)uVar63,
                                                                      cVar32 + cVar37)))))));
  puVar114[0x10] =
       CONCAT17(cVar32 + (char)uVar59,
                CONCAT16(cVar32 + cVar18,
                         CONCAT15(cVar32 + (char)uVar60,
                                  CONCAT14(cVar32 + cVar36,
                                           CONCAT13(cVar32 + (char)uVar58,
                                                    CONCAT12(cVar32 + cVar4,
                                                             CONCAT11(cVar32 + (char)uVar57,
                                                                      cVar32 + cVar3)))))));
  puVar114[0x13] =
       CONCAT17(cVar32 + (char)uVar71,
                CONCAT16(cVar32 + cVar22,
                         CONCAT15(cVar32 + (char)uVar72,
                                  CONCAT14(cVar32 + cVar40,
                                           CONCAT13(cVar32 + (char)uVar70,
                                                    CONCAT12(cVar32 + cVar8,
                                                             CONCAT11(cVar32 + (char)uVar69,
                                                                      cVar32 + cVar7)))))));
  puVar114[0x12] =
       CONCAT17(cVar32 + (char)uVar67,
                CONCAT16(cVar32 + cVar21,
                         CONCAT15(cVar32 + (char)uVar68,
                                  CONCAT14(cVar32 + cVar39,
                                           CONCAT13(cVar32 + (char)uVar66,
                                                    CONCAT12(cVar32 + cVar6,
                                                             CONCAT11(cVar32 + (char)uVar65,
                                                                      cVar32 + cVar5)))))));
  puVar114[0x15] =
       CONCAT17(cVar32 + (char)uVar79,
                CONCAT16(cVar32 + cVar24,
                         CONCAT15(cVar32 + (char)uVar80,
                                  CONCAT14(cVar32 + cVar42,
                                           CONCAT13(cVar32 + (char)uVar78,
                                                    CONCAT12(cVar32 + cVar12,
                                                             CONCAT11(cVar32 + (char)uVar77,
                                                                      cVar32 + cVar11)))))));
  puVar114[0x14] =
       CONCAT17(cVar32 + (char)uVar75,
                CONCAT16(cVar32 + cVar23,
                         CONCAT15(cVar32 + (char)uVar76,
                                  CONCAT14(cVar32 + cVar41,
                                           CONCAT13(cVar32 + (char)uVar74,
                                                    CONCAT12(cVar32 + cVar10,
                                                             CONCAT11(cVar32 + (char)uVar73,
                                                                      cVar32 + cVar9)))))));
  uVar98 = (decltype(uVar98))lift_load(&_UNK_0098b038, 0, 8);
  uVar97 = (decltype(uVar97))lift_load(&_DAT_0098b030, 0, 8);
  puVar114[0x17] =
       CONCAT17(cVar32 + (char)uVar86,
                CONCAT16(cVar32 + cVar27,
                         CONCAT15(cVar32 + (char)uVar88,
                                  CONCAT14(cVar32 + cVar45,
                                           CONCAT13(cVar32 + (char)uVar85,
                                                    CONCAT12(cVar32 + cVar26,
                                                             CONCAT11(cVar32 + (char)uVar87,
                                                                      cVar32 + cVar44)))))));
  puVar114[0x16] =
       CONCAT17(cVar32 + (char)uVar83,
                CONCAT16(cVar32 + cVar25,
                         CONCAT15(cVar32 + (char)uVar84,
                                  CONCAT14(cVar32 + cVar43,
                                           CONCAT13(cVar32 + (char)uVar82,
                                                    CONCAT12(cVar32 + cVar14,
                                                             CONCAT11(cVar32 + (char)uVar81,
                                                                      cVar32 + cVar13)))))));
  puVar114[0x19] =
       CONCAT17(cVar32 + (char)uVar94,
                CONCAT16(cVar32 + cVar31,
                         CONCAT15(cVar32 + (char)uVar96,
                                  CONCAT14(cVar32 + cVar49,
                                           CONCAT13(cVar32 + (char)uVar93,
                                                    CONCAT12(cVar32 + cVar30,
                                                             CONCAT11(cVar32 + (char)uVar95,
                                                                      cVar32 + cVar48)))))));
  puVar114[0x18] =
       CONCAT17(cVar32 + (char)uVar90,
                CONCAT16(cVar32 + cVar29,
                         CONCAT15(cVar32 + (char)uVar92,
                                  CONCAT14(cVar32 + cVar47,
                                           CONCAT13(cVar32 + (char)uVar89,
                                                    CONCAT12(cVar32 + cVar28,
                                                             CONCAT11(cVar32 + (char)uVar91,
                                                                      cVar32 + cVar46)))))));
  uVar102 = (decltype(uVar102))lift_load(&_UNK_0098b0b8, 0, 8);
  uVar101 = (decltype(uVar101))lift_load(&_DAT_0098b0b0, 0, 8);
  uVar100 = (decltype(uVar100))lift_load(&_UNK_0098b078, 0, 8);
  uVar99 = (decltype(uVar99))lift_load(&_DAT_0098b070, 0, 8);
  cVar5 = *(char *)_DAT_0098b040;
  uVar50 = *(ulong *)_DAT_0098b040 >> 0x20;
  cVar1 = *(char *)_UNK_0098b048;
  uVar117 = *(ulong *)_UNK_0098b048 >> 0x20;
  cVar6 = *(char *)_DAT_0098b080;
  uVar53 = *(ulong *)_DAT_0098b080 >> 0x20;
  cVar2 = *(char *)_UNK_0098b088;
  uVar51 = *(ulong *)_UNK_0098b088 >> 0x20;
  cVar7 = *(char *)_DAT_0098b090;
  uVar54 = *(ulong *)_DAT_0098b090 >> 0x20;
  cVar3 = *(char *)_UNK_0098b098;
  uVar52 = *(ulong *)_UNK_0098b098 >> 0x20;
  cVar8 = *(char *)_DAT_0098b0a0;
  uVar56 = *(ulong *)_DAT_0098b0a0 >> 0x20;
  cVar4 = *(char *)_UNK_0098b0a8;
  uVar55 = *(ulong *)_UNK_0098b0a8 >> 0x20;
  puVar114[0x1b] =
       CONCAT17(cVar32 + (char)(*(ulong *)_UNK_0098b068 >> 0x20),
                CONCAT16(cVar32 + *(char *)_UNK_0098b068,
                         CONCAT15(cVar32 + (char)(*(ulong *)_DAT_0098b060 >> 0x20),
                                  CONCAT14(cVar32 + *(char *)_DAT_0098b060,
                                           CONCAT13(cVar32 + (char)(*(ulong *)_UNK_0098b058 >> 0x20),
                                                    CONCAT12(cVar32 + *(char *)_UNK_0098b058,
                                                             CONCAT11(cVar32 + (char)(*(ulong *)_DAT_0098b050 >> 0x20),
                                                  cVar32 + *(char *)_DAT_0098b050)))))));
  puVar114[0x1a] =
       CONCAT17(cVar32 + (char)uVar117,
                CONCAT16(cVar32 + cVar1,
                         CONCAT15(cVar32 + (char)uVar50,
                                  CONCAT14(cVar32 + cVar5,
                                           CONCAT13(cVar32 + (char)((ulong)uVar98 >> 0x20),
                                                    CONCAT12(cVar32 + (char)uVar98,
                                                             CONCAT11(cVar32 + (char)((ulong)uVar97
                                                                                     >> 0x20),
                                                                      cVar32 + (char)uVar97)))))));
  puVar114[0x1d] =
       CONCAT17(cVar32 + (char)((ulong)uVar102 >> 0x20),
                CONCAT16(cVar32 + (char)uVar102,
                         CONCAT15(cVar32 + (char)((ulong)uVar101 >> 0x20),
                                  CONCAT14(cVar32 + (char)uVar101,
                                           CONCAT13(cVar32 + (char)uVar55,
                                                    CONCAT12(cVar32 + cVar4,
                                                             CONCAT11(cVar32 + (char)uVar56,
                                                                      cVar32 + cVar8)))))));
  puVar114[0x1c] =
       CONCAT17(cVar32 + (char)uVar52,
                CONCAT16(cVar32 + cVar3,
                         CONCAT15(cVar32 + (char)uVar54,
                                  CONCAT14(cVar32 + cVar7,
                                           CONCAT13(cVar32 + (char)uVar51,
                                                    CONCAT12(cVar32 + cVar2,
                                                             CONCAT11(cVar32 + (char)uVar53,
                                                                      cVar32 + cVar6)))))));
  if (iVar119 == 0x10) {
    cVar2 = *(char *)_DAT_0098b0c0;
    uVar50 = *(ulong *)_DAT_0098b0c0 >> 0x20;
    cVar1 = *(char *)_UNK_0098b0c8;
    uVar117 = *(ulong *)_UNK_0098b0c8 >> 0x20;
    puVar114[0x1f] =
         CONCAT17(cVar32 + (char)(*(ulong *)_UNK_0098b0e8 >> 0x20),
                  CONCAT16(cVar32 + *(char *)_UNK_0098b0e8,
                           CONCAT15(cVar32 + (char)(*(ulong *)_DAT_0098b0e0 >> 0x20),
                                    CONCAT14(cVar32 + *(char *)_DAT_0098b0e0,
                                             CONCAT13(cVar32 + (char)(*(ulong *)_UNK_0098b0d8 >> 0x20),
                                                      CONCAT12(cVar32 + *(char *)_UNK_0098b0d8,
                                                               CONCAT11(cVar32 + (char)(*(ulong *)_DAT_0098b0d0 >> 0x20),
                                                  cVar32 + *(char *)_DAT_0098b0d0)))))));
    puVar114[0x1e] =
         CONCAT17(cVar32 + (char)uVar117,
                  CONCAT16(cVar32 + cVar1,
                           CONCAT15(cVar32 + (char)uVar50,
                                    CONCAT14(cVar32 + cVar2,
                                             CONCAT13(cVar32 + (char)((ulong)uVar100 >> 0x20),
                                                      CONCAT12(cVar32 + (char)uVar100,
                                                               CONCAT11(cVar32 + (char)((ulong)
                                                  uVar99 >> 0x20),cVar32 + (char)uVar99)))))));
  }
  iVar119 = uVar112 + iVar118;
  iVar115 = iVar115 - iVar118;
  if (iVar118 != iVar108) {
    *(char *)(lVar111 + iVar119) = (char)iVar119;
    if (iVar115 != 1) {
      *(char *)(lVar111 + (iVar119 + 1)) = (char)(iVar119 + 1);
      if (iVar115 != 2) {
        *(char *)(lVar111 + (iVar119 + 2)) = (char)(iVar119 + 2);
        if (iVar115 != 3) {
          *(char *)(lVar111 + (iVar119 + 3)) = (char)(iVar119 + 3);
          if (iVar115 != 4) {
            *(char *)(lVar111 + (iVar119 + 4)) = (char)(iVar119 + 4);
            if (iVar115 != 5) {
              *(char *)(lVar111 + (iVar119 + 5)) = (char)(iVar119 + 5);
              if (iVar115 != 6) {
                *(char *)(lVar111 + (iVar119 + 6)) = (char)(iVar119 + 6);
                if (iVar115 != 7) {
                  *(char *)(lVar111 + (iVar119 + 7)) = (char)(iVar119 + 7);
                  if (iVar115 != 8) {
                    *(char *)(lVar111 + (iVar119 + 8)) = (char)(iVar119 + 8);
                    if (iVar115 != 9) {
                      *(char *)(lVar111 + (iVar119 + 9)) = (char)(iVar119 + 9);
                      if (iVar115 != 10) {
                        *(char *)(lVar111 + (iVar119 + 10)) = (char)(iVar119 + 10);
                        if (iVar115 != 0xb) {
                          *(char *)(lVar111 + (iVar119 + 0xb)) = (char)(iVar119 + 0xb);
                          if (iVar115 != 0xc) {
                            *(char *)(lVar111 + (iVar119 + 0xc)) = (char)(iVar119 + 0xc);
                            if (iVar115 != 0xd) {
                              *(char *)(lVar111 + (iVar119 + 0xd)) = (char)(iVar119 + 0xd);
                              if (iVar115 != 0xe) {
                                *(char *)(lVar111 + (iVar119 + 0xe)) = (char)(iVar119 + 0xe);
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  memset((void *)((long)__s + 0x300),0xff,0x200);
  if (((*(int *)((long)param_1 + 0x8c) == 0) || (uVar109 = *(uint *)(param_1 + 0x11), uVar109 == 0))
     || (iVar108 = (int)param_1[0x12], iVar108 < 1)) {
    puVar114 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar114 + 5) = 0x21;
    lift_fcall((unsigned long)(*puVar114), param_1);
    uVar109 = *(uint *)(param_1 + 0x11);
    iVar108 = (int)param_1[0x12];
  }
  if ((ulong)uVar109 * (long)iVar108 != ((ulong)uVar109 * (long)iVar108 & 0xffffffff)) {
    puVar114 = (undefined8 *)*param_1;
    *(undefined4 *)(puVar114 + 5) = 0x48;
    lift_fcall((unsigned long)(*puVar114), param_1);
  }
  lVar111 = param_1[0x32];
  *(undefined4 *)(puVar110 + 3) = 0;
  if ((int)lVar111 == 0) {
    uVar109 = 0;
    if (((((((*(uint *)((long)param_1 + 0x3c) & 0xfffffffb) == 3) && ((int)param_1[7] == 3)) &&
          (((int)param_1[8] == 2 &&
           (((int)param_1[0x12] == 3 && (*(int *)((long)param_1 + 0x18c) == 0)))))) &&
         (lVar111 = param_1[0x26], *(int *)(lVar111 + 8) == 2)) &&
        ((((*(int *)(lVar111 + 0x68) == 1 && (*(int *)(lVar111 + 200) == 1)) &&
          (*(int *)(lVar111 + 0xc) < 3)) &&
         ((*(int *)(lVar111 + 0x6c) == 1 && (*(int *)(lVar111 + 0xcc) == 1)))))) &&
       (((iVar108 = *(int *)(lVar111 + 0x24), iVar108 == (int)param_1[0x35] &&
         ((iVar108 == *(int *)(lVar111 + 0x84) && (iVar108 == *(int *)(lVar111 + 0xe4))))) &&
        ((iVar108 = *(int *)(lVar111 + 0x28), iVar108 == *(int *)((long)param_1 + 0x1ac) &&
         (iVar108 == *(int *)(lVar111 + 0x88))))))) {
      uVar109 = (uint)(iVar108 == *(int *)(lVar111 + 0xe8));
    }
  }
  else {
    uVar109 = 0;
  }
  iVar108 = *(int *)((long)param_1 + 0x6c);
  *(uint *)((long)puVar110 + 0x1c) = uVar109;
  puVar110[4] = (undefined8)(0);
  puVar110[5] = (undefined8)(0);
  if (iVar108 == 0) {
    *(undefined4 *)((long)param_1 + 0x7c) = 0;
    *(undefined4 *)(param_1 + 0x10) = 0;
    *(undefined4 *)((long)param_1 + 0x84) = 0;
  }
  else {
    if ((int)param_1[0xb] == 0) {
      *(undefined4 *)((long)param_1 + 0x7c) = 0;
      *(undefined4 *)(param_1 + 0x10) = 0;
      *(undefined4 *)((long)param_1 + 0x84) = 0;
    }
    if (*(int *)((long)param_1 + 0x5c) == 0) {
      if ((int)param_1[0x12] != 3) goto LAB_0098a930;
LAB_0098abf0:
      if (param_1[0x14] == 0) {
        if (*(int *)((long)param_1 + 0x74) == 0) {
          *(undefined4 *)((long)param_1 + 0x7c) = 1;
        }
        else {
          *(undefined4 *)((long)param_1 + 0x84) = 1;
          if (*(int *)((long)param_1 + 0x7c) == 0) goto LAB_0098ac08;
        }
        goto LAB_0098a944;
      }
      *(undefined4 *)(param_1 + 0x10) = 1;
      if (*(int *)((long)param_1 + 0x7c) != 0) goto LAB_0098a944;
LAB_0098ac08:
      lVar111 = param_1[0x10];
    }
    else {
      puVar114 = (undefined8 *)*param_1;
      *(undefined4 *)(puVar114 + 5) = 0x30;
      lift_fcall((unsigned long)(*puVar114), param_1);
      if ((int)param_1[0x12] == 3) goto LAB_0098abf0;
LAB_0098a930:
      *(undefined4 *)(param_1 + 0x10) = 0;
      *(undefined4 *)((long)param_1 + 0x7c) = 1;
      *(undefined4 *)((long)param_1 + 0x84) = 0;
      param_1[0x14] = 0;
LAB_0098a944:
      jinit_1pass_quantizer(param_1);
      puVar110[4] = (undefined8)(param_1[0x52]);
      lVar111 = param_1[0x10];
    }
    if (lVar111 != 0) {
      jinit_2pass_quantizer(param_1);
      puVar110[5] = (undefined8)(param_1[0x52]);
      iVar108 = *(int *)((long)param_1 + 0x5c);
      goto joined_r0x0098aa5c;
    }
  }
  iVar108 = *(int *)((long)param_1 + 0x5c);
joined_r0x0098aa5c:
  if (iVar108 == 0) {
    if (*(int *)((long)puVar110 + 0x1c) == 0) {
      jinit_color_deconverter(param_1);
      jinit_upsampler(param_1);
    }
    else {
      jinit_merged_upsampler(param_1);
    }
    jinit_d_post_controller(param_1,*(undefined4 *)((long)param_1 + 0x84));
    jinit_inverse_dct(param_1);
    iVar108 = (int)param_1[0x28];
  }
  else {
    jinit_inverse_dct(param_1);
    iVar108 = (int)param_1[0x28];
  }
  if (iVar108 == 0) {
    jinit_huff_decoder(param_1);
  }
  else {
    jinit_arith_decoder(param_1);
  }
  bVar107 = true;
  if (*(int *)(param_1[0x4c] + 0x20) == 0) {
    bVar107 = (int)param_1[0xb] != 0;
  }
  jinit_d_coef_controller(param_1,bVar107);
  if (*(int *)((long)param_1 + 0x5c) == 0) {
    jinit_d_main_controller(param_1,0);
  }
  lift_icall((void *)(param_1[1] + 0x30), param_1);
  lift_icall((void *)(param_1[0x4c] + 0x10), param_1);
  lVar111 = param_1[2];
  if (((lVar111 != 0) && ((int)param_1[0xb] == 0)) && (*(int *)(param_1[0x4c] + 0x20) != 0)) {
    if (*(int *)((long)param_1 + 0x13c) == 0) {
      iVar108 = (int)param_1[7];
    }
    else {
      iVar108 = (int)param_1[7] * 3 + 2;
    }
    iVar115 = *(int *)((long)param_1 + 0x84);
    iVar118 = *(int *)(puVar110 + 3);
    *(ulong *)(lVar111 + 0x10) = (ulong)*(uint *)(param_1 + 0x36) * (long)iVar108;
    *(undefined8 *)(lVar111 + 8) = 0;
    uVar113 = 3;
    if (iVar115 == 0) {
      uVar113 = 2;
    }
    *(undefined4 *)(lVar111 + 0x18) = 0;
    *(undefined4 *)(lVar111 + 0x1c) = uVar113;
    *(int *)(puVar110 + 3) = iVar118 + 1;
  }
  return;
}

static lift_fn_register lift_reg_lift_c_jinit_master_decompress_88a0a0(0x88a0a0UL, (void *)static_cast<void (*)(long *)>(&lift_c_jinit_master_decompress));
