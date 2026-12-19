#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
extern "C" void FUN_0049d9c8(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8) LIFT_C_LABEL("FUN_0049d9c8");
// changeMainSceneShow @ 0x49c598

/* CMenuCampMain_changeMainSceneShow(bool) */

void __thiscall CMenuCampMain_changeMainSceneShow(CMenuCampMain *self,bool param_1)

{
  long lVar1;
  long lVar2;
  char *pcVar3;
  long lVar4;
  void *pvVar5;
  undefined8 extraout_x1;
  undefined8 extraout_x1_00;
  ulong uVar6;
  long lVar7;
  long *plVar8;
  undefined8 uVar9;
  ulong uVar10;
  int iVar11;
  ulong uVar12;
  lift_vreg auVar13;
    alignas(8) unsigned char frame_98[0x18];
    alignas(8) unsigned char frame_80[0x18];
  char acStack_68 [16];
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  lVar7 = *(long *)(((unsigned char *)self) + 0x180);
  lVar1 = *(long *)(((unsigned char *)self) + 0x188);
  if (param_1) {
    if (lVar1 != lVar7) {
      uVar12 = 0;
      do {
        CSprSSBP_DestroySSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),*(StInfoSSAE **)(lVar7 + uVar12 * 0x30));
        lVar7 = *(long *)(((unsigned char *)self) + 0x180);
        if ((ulong)((*(long *)(((unsigned char *)self) + 0x188) - lVar7 >> 4) * -0x5555555555555555) <= uVar12) {
LAB_0049c75c:
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        uVar6 = 0;
        uVar10 = 1;
        while( true ) {
          lVar7 = lVar7 + uVar12 * 0x30;
          plVar8 = (long *)(lVar7 + 0x18);
          lVar7 = *(long *)(lVar7 + 0x10);
          if ((ulong)(*plVar8 - lVar7 >> 3) <= uVar6) break;
          CSprSSBP_DestroySSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),*(StInfoSSAE **)(lVar7 + uVar6 * 8));
          lVar7 = *(long *)(((unsigned char *)self) + 0x180);
          uVar6 = uVar10;
          uVar10 = (ulong)((int)uVar10 + 1);
          if ((ulong)((*(long *)(((unsigned char *)self) + 0x188) - lVar7 >> 4) * -0x5555555555555555) <= uVar12)
          goto LAB_0049c75c;
        }
        *plVar8 = lVar7;
        lVar7 = *(long *)(((unsigned char *)self) + 0x180);
        uVar12 = (ulong)((int)uVar12 + 1);
        lVar1 = *(long *)(((unsigned char *)self) + 0x188);
      } while (uVar12 < (ulong)((*(long *)(((unsigned char *)self) + 0x188) - lVar7 >> 4) * -0x5555555555555555));
    }
    while (lVar4 = lVar1, lVar4 != lVar7) {
      pvVar5 = *(void **)(lVar4 + -0x20);
      lVar1 = lVar4 + -0x30;
      if (pvVar5 != (void *)0x0) {
        *(void **)(lVar4 + -0x18) = pvVar5;
        lift_delete(pvVar5);
      }
    }
    *(long *)(((unsigned char *)self) + 0x188) = lVar7;
    CMenuCampMain_CreateCharaButton(self);
  }
  else {
    if (lVar1 != lVar7) {
      uVar12 = 0;
      do {
        CSprSSBP_DestroySSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),*(StInfoSSAE **)(lVar7 + uVar12 * 0x30));
        if ((ulong)((*(long *)(((unsigned char *)self) + 0x188) - *(long *)(((unsigned char *)self) + 0x180) >> 4) * -0x5555555555555555)
            <= uVar12) goto LAB_0049c75c;
        CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(*(long *)(((unsigned char *)self) + 0x180) + uVar12 * 0x30 + 8),false);
        lVar7 = *(long *)(((unsigned char *)self) + 0x180);
        if ((ulong)((*(long *)(((unsigned char *)self) + 0x188) - lVar7 >> 4) * -0x5555555555555555) <= uVar12)
        goto LAB_0049c75c;
        uVar6 = 0;
        uVar10 = 1;
        while( true ) {
          lVar7 = lVar7 + uVar12 * 0x30;
          plVar8 = (long *)(lVar7 + 0x18);
          lVar7 = *(long *)(lVar7 + 0x10);
          if ((ulong)(*plVar8 - lVar7 >> 3) <= uVar6) break;
          CSprSSBP_DestroySSAE(*(CSprSSBP **)(((unsigned char *)self) + 0xe8),*(StInfoSSAE **)(lVar7 + uVar6 * 8));
          lVar7 = *(long *)(((unsigned char *)self) + 0x180);
          uVar6 = uVar10;
          uVar10 = (ulong)((int)uVar10 + 1);
          if ((ulong)((*(long *)(((unsigned char *)self) + 0x188) - lVar7 >> 4) * -0x5555555555555555) <= uVar12)
          goto LAB_0049c75c;
        }
        *plVar8 = lVar7;
        lVar7 = *(long *)(((unsigned char *)self) + 0x180);
        uVar12 = (ulong)((int)uVar12 + 1);
        lVar1 = *(long *)(((unsigned char *)self) + 0x188);
      } while (uVar12 < (ulong)((*(long *)(((unsigned char *)self) + 0x188) - lVar7 >> 4) * -0x5555555555555555));
    }
    while (lVar4 = lVar1, lVar4 != lVar7) {
      pvVar5 = *(void **)(lVar4 + -0x20);
      lVar1 = lVar4 + -0x30;
      if (pvVar5 != (void *)0x0) {
        *(void **)(lVar4 + -0x18) = pvVar5;
        lift_delete(pvVar5);
      }
    }
    *(long *)(((unsigned char *)self) + 0x188) = lVar7;
  }
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x140),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x148),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x150),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x158),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x160),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x168),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x170),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x178),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x138),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x130),param_1);
  CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + 0x128),param_1);
  if (param_1) {
    uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
    auVar13 = CampDataBaseManager_getCommonData(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    FUN_0049d9c8(acStack_68,LIFT_LANE(auVar13, 8, 8),"%d",*(undefined1 *)(LIFT_LANE(auVar13, 0, 8) + 0xf));
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049c8a8 to 0049c8b3 has its CatchHandler @ 0049cd4c */
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x0,pvVar5);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
    auVar13 = CampDataBaseManager_getNowPriod(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    FUN_0049d9c8(acStack_68,LIFT_LANE(auVar13, 8, 8),"%d",LIFT_LANE(auVar13, 0, 8) & 0xffffffff);
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049c908 to 0049c913 has its CatchHandler @ 0049cd48 */
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x1,pvVar5);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
    auVar13 = CampDataBaseManager_getPriodMax(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    FUN_0049d9c8(acStack_68,LIFT_LANE(auVar13, 8, 8),"%d",LIFT_LANE(auVar13, 0, 8) & 0xffffffff);
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049c968 to 0049c973 has its CatchHandler @ 0049cd44 */
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x2,pvVar5);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    auVar13 = Lib_SceneManasger_GetGameTime();
    iVar11 = LIFT_LANE(auVar13, 0, 4) + (int)(LIFT_LANE(auVar13, 0, 8) / 0xe10) * -0xe10;
    if (iVar11 < 600) {
      lift_string_lift_string(((lift_string *)frame_80),"0");
                    /* try { // try from 0049c9e0 to 0049ca03 has its CatchHandler @ 0049cd34 */
      FUN_0049d9c8(acStack_68,extraout_x1,"%d",iVar11 / 0x3c);
      lift_string_lift_string(((lift_string *)frame_98),acStack_68);
      uVar12 = (ulong)((byte)((unsigned char *)frame_98)[0] >> 1);
      pcVar3 = (char *)((ulong)((lift_string *)frame_98) | 1);
      if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
        uVar12 = (*((ulong *)((char *)frame_98 + 0x8)));
        pcVar3 = (*((char **)((char *)frame_98 + 0x10)));
      }
                    /* try { // try from 0049ca20 to 0049ca27 has its CatchHandler @ 0049cd0c */
      lift_string_append(((lift_string *)frame_80),pcVar3,uVar12);
      if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_98 + 0x10))));
      }
      pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
      if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
        pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
      }
                    /* try { // try from 0049ca54 to 0049ca5b has its CatchHandler @ 0049cd04 */
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x130),(char *)0x4,pvVar5);
    }
    else {
      uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
      FUN_0049d9c8(acStack_68,LIFT_LANE(auVar13, 8, 8),"%d",iVar11 / 0x3c);
      lift_string_lift_string(((lift_string *)frame_80),acStack_68);
      pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
      if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
        pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
      }
                    /* try { // try from 0049ca9c to 0049caa7 has its CatchHandler @ 0049cd08 */
      CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x4,pvVar5);
    }
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    if (iVar11 % 0x3c < 10) {
      lift_string_lift_string(((lift_string *)frame_80),"0");
                    /* try { // try from 0049cad8 to 0049cafb has its CatchHandler @ 0049cd30 */
      FUN_0049d9c8(acStack_68,extraout_x1_00,"%d",iVar11 % 0x3c);
      lift_string_lift_string(((lift_string *)frame_98),acStack_68);
      uVar12 = (ulong)((byte)((unsigned char *)frame_98)[0] >> 1);
      pcVar3 = (char *)((ulong)((lift_string *)frame_98) | 1);
      if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
        uVar12 = (*((ulong *)((char *)frame_98 + 0x8)));
        pcVar3 = (*((char **)((char *)frame_98 + 0x10)));
      }
                    /* try { // try from 0049cb18 to 0049cb1f has its CatchHandler @ 0049cd00 */
      lift_string_append(((lift_string *)frame_80),pcVar3,uVar12);
      if (((byte)((unsigned char *)frame_98)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_98 + 0x10))));
      }
      pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
      if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
        pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
      }
                    /* try { // try from 0049cb4c to 0049cb53 has its CatchHandler @ 0049ccfc */
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x130),(char *)0x3,pvVar5);
    }
    else {
      uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
      FUN_0049d9c8(acStack_68);
      lift_string_lift_string(((lift_string *)frame_80),acStack_68);
      pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
      if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
        pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
      }
                    /* try { // try from 0049cb94 to 0049cb9f has its CatchHandler @ 0049ccf8 */
      CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x3,pvVar5);
    }
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
    FUN_0049d9c8(acStack_68);
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049cbec to 0049cbf7 has its CatchHandler @ 0049cd2c */
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x5,pvVar5);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
    auVar13 = CampDataBaseManager_getMatPower(*(CampDataBaseManager **)(((unsigned char *)self) + 0xe0));
    FUN_0049d9c8(acStack_68,LIFT_LANE(auVar13, 8, 8),"%u",LIFT_LANE(auVar13, 0, 8) & 0xffffffff);
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049cc4c to 0049cc57 has its CatchHandler @ 0049cd28 */
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x6,pvVar5);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
    uVar9 = *(undefined8 *)(((unsigned char *)self) + 0x130);
    auVar13 = CampDataBaseManager_getValkyrieValuePoint();
    FUN_0049d9c8(acStack_68,LIFT_LANE(auVar13, 8, 8),"%d",LIFT_LANE(auVar13, 0, 8) & 0xffffffff);
    lift_string_lift_string(((lift_string *)frame_80),acStack_68);
    pvVar5 = (void *)((ulong)((lift_string *)frame_80) | 1);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      pvVar5 = (*((void **)((char *)frame_80 + 0x10)));
    }
                    /* try { // try from 0049ccac to 0049ccb7 has its CatchHandler @ 0049cd24 */
    CSprSSBP_StInfoSSAE_SetString((int)uVar9,(char *)0x7,pvVar5);
    if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_80 + 0x10))));
    }
  }
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuCampMain_changeMainSceneShow(0x39c598UL, (void *)static_cast<void (*)(CMenuCampMain *, bool)>(&CMenuCampMain_changeMainSceneShow));
