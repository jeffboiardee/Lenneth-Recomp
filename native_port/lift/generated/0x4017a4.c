#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SaveGameCenterData @ 0x4017a4

/* fine_lib_Lib_GameCenterManager_SaveGameCenterData() */

void __thiscall fine_lib_Lib_GameCenterManager_SaveGameCenterData(Lib_GameCenterManager *self)

{
  long lVar1;
  uint uVar2;
  long lVar3;
  Lib_GameCenterManager *pLVar4;
  undefined *puVar5;
  uint uVar6;
  long *plVar7;
  Lib_GameCenterManager *pLVar8;
  void *extraout_x1;
  ulong uVar9;
  CVPDataBase *this_00;
  ulong uVar10;
  long lVar11;
    alignas(8) unsigned char frame_10c8[0x18];
  alignas(8) unsigned char aDStack_10b0[0x10];
  ulong local_10a0;
  undefined8 uStack_1098;
  void *local_1090;
  undefined8 uStack_1088;
  undefined8 uStack_1080;
  undefined4 uStack_1078;
  undefined4 uStack_1074;
  undefined4 uStack_1070;
  undefined1 uStack_106c;
  undefined7 uStack_106b;
  undefined1 uStack_1064;
  undefined1 local_1058;
  undefined1 auStack_1057 [7];
  undefined1 uStack_1050;
  undefined1 auStack_104f [8];
  undefined1 auStack_1047 [8];
  undefined1 auStack_103f [15];
  undefined1 auStack_1030 [12];
  undefined8 auStack_1024 [501];
  byte local_77;
  byte local_76;
  byte local_75;
  byte local_74;
  byte local_73;
  byte local_72;
  byte local_71;
  byte local_70;
  byte local_6f;
  byte local_6e;
  byte local_6d;
  byte local_6c;
  byte local_6b;
  byte local_6a;
  byte local_69;
  byte local_68;
  byte local_67;
  byte local_66;
  byte local_65;
  byte local_64;
  byte local_63;
  byte local_62;
  byte local_61;
  byte local_60;
  byte local_5f;
  byte local_5e;
  byte local_5d;
  byte local_5c;
  byte local_5b;
  byte local_5a;
  byte local_59;
  long local_58;
  
  lVar3 = tpidr_el0;
  local_58 = *(long *)(lVar3 + 0x28);
  memset(&local_1058,0,0x1000);
  uVar6 = (*(uint *)self & 0xff00ff00) >> 8 | (*(uint *)self & 0xff00ff) << 8;
  (*(uint32_t *)((char *)&auStack_1057 + 3)) = uVar6 >> 0x10 | uVar6 << 0x10;
  uVar6 = *(uint *)(((unsigned char *)self) + 4);
  uVar2 = (uVar6 & 0xff00ff00) >> 8 | (uVar6 & 0xff00ff) << 8;
  _uStack_1050 = uVar2 >> 0x10 | uVar2 << 0x10;
  if (uVar6 != 0) {
    uVar10 = 0;
    lVar11 = 0xc;
    pLVar4 = (Lib_GameCenterManager *)(self);
    do {
      uStack_106b = 0;
      uStack_1064 = 0;
      uStack_1070 = 0;
      uStack_106c = 0;
      uStack_1088 = 0;
      local_1090 = (void *)0x0;
      uStack_1078 = 0;
      uStack_1074 = 0;
      uStack_1080 = 0;
      uStack_1098 = 0;
      local_10a0 = 0;
      if (((byte)((unsigned char *)pLVar4)[8] & 1) == 0) {
        uVar9 = (ulong)((byte)((unsigned char *)pLVar4)[8] >> 1);
        if (0x3b < uVar9) {
          uVar9 = 0x3c;
        }
        pLVar8 = (Lib_GameCenterManager *)(((unsigned char *)pLVar4) + 9);
      }
      else {
        uVar9 = *(ulong *)(((unsigned char *)pLVar4) + 0x10);
        pLVar8 = (Lib_GameCenterManager *)(*(Lib_GameCenterManager **)(((unsigned char *)pLVar4) + 0x18));
        if (0x3b < uVar9) {
          uVar9 = 0x3c;
        }
      }
      __memcpy_chk(&local_10a0,pLVar8,uVar9,0x3d);
      lVar11 = (long)(int)lVar11;
      *(ulong *)(auStack_1030 + lVar11) = CONCAT44(uStack_1074,uStack_1078);
      *(undefined8 *)(auStack_103f + lVar11 + 7) = uStack_1080;
      *(undefined8 *)(auStack_1057 + lVar11 + 7) = uStack_1098;
      *(ulong *)(auStack_1057 + lVar11 + -1) = local_10a0;
      *(undefined8 *)(auStack_1047 + lVar11 + 7) = uStack_1088;
      *(void **)(auStack_104f + lVar11 + 7) = local_1090;
      *(ulong *)((long)auStack_1024 + lVar11) = CONCAT71(uStack_106b,uStack_106c);
      *(ulong *)(auStack_1030 + lVar11 + 4) = CONCAT44(uStack_1070,uStack_1074);
      lVar11 = lVar11 + 0x3c;
      uVar10 = uVar10 + 1;
      pLVar4 = (Lib_GameCenterManager *)(((unsigned char *)pLVar4) + 0x18);
    } while (uVar10 < *(uint *)(((unsigned char *)self) + 4));
  }
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004018d0 to 004018d3 has its CatchHandler @ 00401b58 */
    CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar5 = this_00;
  }
  uVar6 = (decltype(uVar6))CVPDataBase_CalcCrc32(this_00,&local_1058,0x1000);
  lift_store_n(&auStack_1057, 0, 3, (uint64_t)((uint3)(byte)((uVar6 & 0xff00ff) >> 0x10) |
       (uint3)((((uVar6 & 0xff00ff00) >> 8 | (uVar6 & 0xff00ff) << 8) << 0x10) >> 8)));
  local_1058 = CONCAT31(lift_load(&auStack_1057, 0, 3),(char)(uVar6 >> 0x18)) ^ 0x80;
  lVar11 = 0;
  do {
    lVar1 = lVar11 + 0x20;
    *(ulong *)(auStack_104f + lVar11) = *(ulong *)(auStack_104f + lVar11) ^ 0x8080808080808080;
    *(ulong *)(auStack_1057 + lVar11) = *(ulong *)(auStack_1057 + lVar11) ^ 0x8080808080808080;
    *(ulong *)(auStack_103f + lVar11) = *(ulong *)(auStack_103f + lVar11) ^ 0x8080808080808080;
    *(ulong *)(auStack_1047 + lVar11) = *(ulong *)(auStack_1047 + lVar11) ^ 0x8080808080808080;
    lVar11 = lVar1;
  } while (lVar1 != 0xfe0);
  local_77 = local_77 ^ 0x80;
  local_76 = local_76 ^ 0x80;
  local_75 = local_75 ^ 0x80;
  local_74 = local_74 ^ 0x80;
  local_73 = local_73 ^ 0x80;
  local_72 = local_72 ^ 0x80;
  local_71 = local_71 ^ 0x80;
  local_70 = local_70 ^ 0x80;
  local_6f = local_6f ^ 0x80;
  local_6e = local_6e ^ 0x80;
  local_6d = local_6d ^ 0x80;
  local_6c = local_6c ^ 0x80;
  local_6b = local_6b ^ 0x80;
  local_6a = local_6a ^ 0x80;
  local_69 = local_69 ^ 0x80;
  local_68 = local_68 ^ 0x80;
  local_67 = local_67 ^ 0x80;
  local_66 = local_66 ^ 0x80;
  local_65 = local_65 ^ 0x80;
  local_64 = local_64 ^ 0x80;
  local_63 = local_63 ^ 0x80;
  local_62 = local_62 ^ 0x80;
  local_61 = local_61 ^ 0x80;
  local_60 = local_60 ^ 0x80;
  local_5f = local_5f ^ 0x80;
  local_5e = local_5e ^ 0x80;
  local_5d = local_5d ^ 0x80;
  local_5c = local_5c ^ 0x80;
  local_5b = local_5b ^ 0x80;
  local_5a = local_5a ^ 0x80;
  local_59 = local_59 ^ 0x80;
  cocos2d_Data_Data((Data *)aDStack_10b0);
                    /* try { // try from 00401ab0 to 00401abf has its CatchHandler @ 00401b88 */
  cocos2d_Data_copy((Data *)aDStack_10b0,&local_1058,0x1000);
                    /* try { // try from 00401ac0 to 00401acf has its CatchHandler @ 00401b80 */
  lift_string_lift_string(((lift_string *)frame_10c8),"vp_achive_file.bytes");
                    /* try { // try from 00401ad0 to 00401adb has its CatchHandler @ 00401b70 */
  fine_lib_Lib_FileManager_getSavePathStatic((Lib_FileManager *)((lift_string *)frame_10c8),extraout_x1);
                    /* try { // try from 00401adc to 00401af3 has its CatchHandler @ 00401b90 */
  plVar7 = (long *)cocos2d_FileUtils_getInstance();
  lift_icall((void *)(*plVar7 + 200), plVar7,(Data *)aDStack_10b0,&local_10a0);
  if ((local_10a0 & 1) != 0) {
    lift_delete(local_1090);
  }
  if (((byte)((unsigned char *)frame_10c8)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_10c8 + 0x10))));
  }
                    /* try { // try from 00401b14 to 00401b1b has its CatchHandler @ 00401b88 */
  cocos2d_Data_clear((Data *)aDStack_10b0);
  cocos2d_Data_dtor((Data *)aDStack_10b0);
  if (*(long *)(lVar3 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_GameCenterManager_SaveGameCenterData(0x3017a4UL, (void *)static_cast<void (*)(Lib_GameCenterManager *)>(&fine_lib_Lib_GameCenterManager_SaveGameCenterData));
