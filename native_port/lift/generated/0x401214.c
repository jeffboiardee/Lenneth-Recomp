#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// LoadGameCenterData @ 0x401214

/* fine_lib_Lib_GameCenterManager_LoadGameCenterData() */

void __thiscall fine_lib_Lib_GameCenterManager_LoadGameCenterData(Lib_GameCenterManager *self)

{
  long lVar1;
  ulong *puVar2;
  uint uVar3;
  long lVar4;
  Lib_GameCenterManager *pLVar5;
  undefined *puVar6;
  uint uVar7;
  long *plVar8;
  long lVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  void *extraout_x1;
  CVPDataBase *this_00;
  ulong uVar12;
  Lib_GameCenterManager *pLVar13;
    alignas(8) unsigned char frame_10c8[0x18];
  undefined8 uStack_10c0;
  Data aDStack_10b0 [16];
    alignas(8) unsigned char frame_10a0[0x18];
  undefined8 uStack_1098;
  undefined8 uStack_1088;
  undefined8 local_1080;
  undefined4 uStack_1078;
  undefined4 uStack_1074;
  undefined4 uStack_1070;
  undefined8 uStack_106c;
  undefined8 local_1058;
  ulong uStack_1050;
  void *local_1048;
  ulong auStack_1040 [2];
  undefined8 local_102c [506];
  long local_58;
  
  lVar4 = tpidr_el0;
  local_58 = *(long *)(lVar4 + 0x28);
  lift_string_lift_string
            ((lift_string *)
             ((ulong *)((char *)frame_10a0 + 0x0)),"vp_achive_file.bytes");
                    /* try { // try from 00401254 to 0040125f has its CatchHandler @ 004014ac */
  Lib_FileManager_getSavePathStatic((Lib_FileManager *)((ulong *)((char *)frame_10a0 + 0x0)),extraout_x1);
                    /* try { // try from 00401260 to 00401277 has its CatchHandler @ 004014c8 */
  plVar8 = (long *)cocos2d_FileUtils_getInstance();
  lift_icall((void *)(*plVar8 + 0x20), aDStack_10b0,plVar8,&local_1058);
  if (((uint)local_1058 & 1) != 0) {
    lift_delete(local_1048);
  }
  if (((*((ulong *)((char *)frame_10a0 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_10a0 + 0x10))));
  }
                    /* try { // try from 00401298 to 0040129f has its CatchHandler @ 004014c4 */
  lVar9 = cocos2d_Data_getSize(aDStack_10b0);
  if (0 < lVar9) {
    memset(&local_1058,0,0x1000);
                    /* try { // try from 004012b8 to 004012e7 has its CatchHandler @ 004014c0 */
    lVar9 = cocos2d_Data_getSize(aDStack_10b0);
    if (lVar9 < 0x1001) {
      uVar10 = cocos2d_Data_getSize(aDStack_10b0);
    }
    else {
      uVar10 = 0x1000;
    }
    uVar11 = cocos2d_Data_getBytes(aDStack_10b0);
    __memcpy_chk(&local_1058,uVar11,uVar10,0x1000);
    puVar6 = (decltype(puVar6))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
    lVar9 = 0;
    do {
      puVar2 = (ulong *)((long)auStack_1040 + lVar9 + -0x18);
      lVar1 = lVar9 + 0x20;
      *(ulong *)((long)auStack_1040 + lVar9 + -0x10) =
           *(ulong *)((long)auStack_1040 + lVar9 + -0x10) ^ 0x8080808080808080;
      *puVar2 = *puVar2 ^ 0x8080808080808080;
      uVar3 = (uint)local_1058;
      *(ulong *)((long)auStack_1040 + lVar9) =
           *(ulong *)((long)auStack_1040 + lVar9) ^ 0x8080808080808080;
      *(ulong *)((long)auStack_1040 + lVar9 + -8) =
           *(ulong *)((long)auStack_1040 + lVar9 + -8) ^ 0x8080808080808080;
      lVar9 = lVar1;
    } while (lVar1 != 0x1000);
    (*(uint32_t *)((char *)&local_1058 + 0)) = 0;
    this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
    if (this_00 == (CVPDataBase *)0x0) {
                    /* try { // try from 0040133c to 00401343 has its CatchHandler @ 004014bc */
      this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00401348 to 0040134b has its CatchHandler @ 0040149c */
      CVPDataBase_CVPDataBase(this_00);
      *(CVPDataBase **)puVar6 = this_00;
    }
                    /* try { // try from 00401350 to 0040135f has its CatchHandler @ 004014bc */
    uVar7 = CVPDataBase_CalcCrc32(this_00,&local_1058,0x1000);
    uVar3 = (uVar3 & 0xff00ff00) >> 8 | (uVar3 & 0xff00ff) << 8;
    if (uVar7 != (uVar3 >> 0x10 | uVar3 << 0x10)) {
                    /* try { // try from 00401458 to 0040145f has its CatchHandler @ 004014bc */
      cocos2d_Data_clear(aDStack_10b0);
      goto LAB_00401460;
    }
    uVar3 = ((*(uint32_t *)((char *)&local_1058 + 4)) & 0xff00ff00) >> 8 | ((*(uint32_t *)((char *)&local_1058 + 4)) & 0xff00ff) << 8;
    *(uint *)self = uVar3 >> 0x10 | uVar3 << 0x10;
    uVar3 = ((uint)uStack_1050 & 0xff00ff00) >> 8 | ((uint)uStack_1050 & 0xff00ff) << 8;
    uVar3 = uVar3 >> 0x10 | uVar3 << 0x10;
    *(uint *)(((unsigned char *)self) + 4) = uVar3;
    if (uVar3 != 0) {
      uVar12 = 0;
      lVar9 = 0xc;
      pLVar5 = (Lib_GameCenterManager *)(self);
      do {
        pLVar13 = (Lib_GameCenterManager *)(((unsigned char *)pLVar5) + 0x18);
        lVar9 = (long)(int)lVar9;
        uStack_1098 = *(undefined8 *)((long)auStack_1040 + lVar9 + -0x10);
        (*((ulong *)((char *)frame_10a0 + 0x0))) = *(ulong *)((long)auStack_1040 + lVar9 + -0x18);
        uStack_1088 = *(undefined8 *)((long)auStack_1040 + lVar9);
        (*((void **)((char *)frame_10a0 + 0x10))) = *(void **)((long)auStack_1040 + lVar9 + -8);
        local_1080 = *(undefined8 *)((long)auStack_1040 + lVar9 + 8);
        uStack_106c = *(undefined8 *)((long)local_102c + lVar9 + 8);
        uStack_1078 = (undefined4)*(undefined8 *)((long)auStack_1040 + lVar9 + 0x10);
        uStack_1074 = (undefined4)*(undefined8 *)((long)local_102c + lVar9);
        uStack_1070 = (undefined4)((ulong)*(undefined8 *)((long)local_102c + lVar9) >> 0x20);
                    /* try { // try from 004013f4 to 004013ff has its CatchHandler @ 004014f4 */
        lift_string_lift_string
                  ((lift_string *
                   )((undefined8 *)((char *)frame_10c8 + 0x0)),(char *)((ulong *)((char *)frame_10a0 + 0x0)));
        lVar9 = lVar9 + 0x3c;
        if (((byte)((unsigned char *)pLVar5)[8] & 1) == 0) {
          *(undefined2 *)(((unsigned char *)pLVar5) + 8) = 0;
        }
        else {
          **(undefined1 **)pLVar13 = 0;
          *(undefined8 *)(((unsigned char *)pLVar5) + 0x10) = 0;
          if (((byte)((unsigned char *)pLVar5)[8] & 1) != 0) {
            lift_delete(*(void **)pLVar13);
            *(undefined8 *)(((unsigned char *)pLVar5) + 8) = 0;
          }
        }
        uVar12 = uVar12 + 1;
        *(undefined8 *)pLVar13 = (*((undefined8 *)((char *)frame_10c8 + 0x10)));
        *(undefined8 *)(((unsigned char *)pLVar5) + 0x10) = uStack_10c0;
        *(undefined8 *)(((unsigned char *)pLVar5) + 8) = (*((undefined8 *)((char *)frame_10c8 + 0x0)));
        pLVar5 = (Lib_GameCenterManager *)(pLVar13);
      } while (uVar12 < *(uint *)(((unsigned char *)self) + 4));
    }
  }
                    /* try { // try from 0040144c to 00401453 has its CatchHandler @ 004014c4 */
  cocos2d_Data_clear(aDStack_10b0);
LAB_00401460:
  cocos2d_Data_dtor(aDStack_10b0);
  if (*(long *)(lVar4 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_GameCenterManager_LoadGameCenterData(0x301214UL, (void *)static_cast<void (*)(Lib_GameCenterManager *)>(&fine_lib_Lib_GameCenterManager_LoadGameCenterData));
