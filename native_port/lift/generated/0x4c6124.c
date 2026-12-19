#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_004ca4f4(...);
// createExpLvUpWin @ 0x4c6124

/* CommonDialog_createExpLvUpWin(CampDataBaseManager*, int, int, int) */

void __thiscall
CommonDialog_createExpLvUpWin(CommonDialog *self,CampDataBaseManager *param_1,int param_2,int param_3,int param_4)

{
  void *pvVar1;
  long lVar2;
  undefined8 uVar3;
  undefined *puVar4;
  StInfoSSAE *pSVar5;
  CSprSSBP *this_00;
  char *pcVar6;
  undefined8 *puVar7;
  CSSBPManager *this_01;
    alignas(8) unsigned char frame_198[0x18];
  StInfoSSAE *local_180;
  undefined4 uStack_178;
  undefined4 uStack_174;
  byte local_d4;
  char acStack_80 [16];
  long local_70;
  
  lVar2 = tpidr_el0;
  local_70 = *(long *)(lVar2 + 0x28);
  CommonDialog_createBackGround(self);
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x260) + 0x48), *(long **)(((unsigned char *)self) + 0x260),1);
  uVar3 = (decltype(uVar3))lift_load(&DAT_009e86d0, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = lift_load(&DAT_009e8668, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x30) = uVar3;
  if (649.0 < *(float *)(((unsigned char *)self) + 0x38)) {
    *(float *)(((unsigned char *)self) + 0x34) = *(float *)(((unsigned char *)self) + 0x38) + 1.0;
  }
  uStack_178 = 0xffffffff;
  local_180 = (StInfoSSAE *)0x0;
  CampDataBaseManager_getCharaInfo(param_1,param_3);
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  this_01 = (CSSBPManager *)(*(CSSBPManager **)lift_load(&PTR_s_pInstance_00bc35b8, 0, 8));
  if (this_01 == (CSSBPManager *)0x0) {
    this_01 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 004c61f4 to 004c61f7 has its CatchHandler @ 004c6d94 */
    CSSBPManager_CSSBPManager(this_01);
    *(CSSBPManager **)puVar4 = this_01;
  }
  this_00 = (CSprSSBP *)CSSBPManager_GetSSBP(this_01,5);
  if ((local_d4 >> 1 & 1) == 0) {
    pcVar6 = (char *)("dlg_param02");
  }
  else {
    pcVar6 = (char *)("dlg_param03");
  }
  local_180 = (StInfoSSAE *)
              CSprSSBP_CreateSSAE(this_00,pcVar6,*(int *)(((unsigned char *)self) + 0x2e4) + 10,
                         *(Node **)(*(long *)(((unsigned char *)self) + 8) + 0x10));
  if (local_180 != (StInfoSSAE *)0x0) {
    CSprSSBP_StInfoSSAE_AddAnime(local_180,"02_lvup",0);
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6290 to 004c629b has its CatchHandler @ 004c6e0c */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x2,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c62f0 to 004c62fb has its CatchHandler @ 004c6e08 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x3,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6350 to 004c635b has its CatchHandler @ 004c6e04 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x4,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c63b0 to 004c63bb has its CatchHandler @ 004c6e00 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x5,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6410 to 004c641b has its CatchHandler @ 004c6dfc */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x6,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6470 to 004c647b has its CatchHandler @ 004c6df8 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x7,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c64d0 to 004c64db has its CatchHandler @ 004c6df4 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x8,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6530 to 004c653b has its CatchHandler @ 004c6df0 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x9,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6590 to 004c659b has its CatchHandler @ 004c6dec */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0xa,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c65f0 to 004c65fb has its CatchHandler @ 004c6de8 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0xb,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6650 to 004c665b has its CatchHandler @ 004c6de4 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0xc,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c66b0 to 004c66bb has its CatchHandler @ 004c6de0 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0xd,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6710 to 004c671b has its CatchHandler @ 004c6ddc */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0xe,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6770 to 004c677b has its CatchHandler @ 004c6dd8 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0xf,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    CSprSSBP_StInfoSSAE_SetString((int)local_180,(char *)0x11,*(undefined8 *)lift_load(&PTR_ExpLvUpMes_00bc3fa8, 0, 8));
    CampDataBaseManager_addExpChara(param_1,param_3,param_2,false);
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c67fc to 004c6807 has its CatchHandler @ 004c6dd4 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x12,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c685c to 004c6867 has its CatchHandler @ 004c6dd0 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x13,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c68bc to 004c68c7 has its CatchHandler @ 004c6dcc */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x14,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c691c to 004c6927 has its CatchHandler @ 004c6dc8 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x15,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c697c to 004c6987 has its CatchHandler @ 004c6dc4 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x16,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c69dc to 004c69e7 has its CatchHandler @ 004c6dc0 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x17,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6a3c to 004c6a47 has its CatchHandler @ 004c6dbc */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x18,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6a9c to 004c6aa7 has its CatchHandler @ 004c6db8 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x19,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6afc to 004c6b07 has its CatchHandler @ 004c6db4 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x1a,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6b5c to 004c6b67 has its CatchHandler @ 004c6db0 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x1b,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6bbc to 004c6bc7 has its CatchHandler @ 004c6dac */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x1c,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6c1c to 004c6c27 has its CatchHandler @ 004c6da8 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x1d,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6c7c to 004c6c87 has its CatchHandler @ 004c6da4 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x1e,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    pSVar5 = (StInfoSSAE *)(local_180);
    CampDataBaseManager_getCharaInfo(param_1,param_3);
    FUN_004ca4f4(acStack_80);
    lift_string_lift_string(((lift_string *)frame_198),acStack_80);
    pvVar1 = (void *)((ulong)((lift_string *)frame_198) | 1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      pvVar1 = (*((void **)((char *)frame_198 + 0x10)));
    }
                    /* try { // try from 004c6cdc to 004c6ce7 has its CatchHandler @ 004c6da0 */
    CSprSSBP_StInfoSSAE_SetString((int)(intptr_t)pSVar5,(char *)0x1f,pvVar1);
    if (((byte)((unsigned char *)frame_198)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_198 + 0x10))));
    }
    CSprSSBP_StInfoSSAE_SetPos(local_180,640.0,360.0);
    puVar7 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x2c0));
    if (puVar7 == *(undefined8 **)(((unsigned char *)self) + 0x2c8)) {
      lift_vector_push_back<CommonDialog_ADD_SSAE_DATA>((void
                  *)(((unsigned char *)self) + 0x2b8),(CommonDialog_ADD_SSAE_DATA *)&local_180);
    }
    else {
      puVar7[1] = (undefined8)(CONCAT44(uStack_174,uStack_178));
      *puVar7 = (undefined8)(local_180);
      *(undefined8 **)(((unsigned char *)self) + 0x2c0) = puVar7 + 2;
    }
    CommonDialog_addCustomOkButton(self,param_4,640.0,628.0);
    *(int *)(((unsigned char *)self) + 0x254) = param_4;
  }
  if (*(long *)(lVar2 + 0x28) != local_70) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialog_createExpLvUpWin(0x3c6124UL, (void *)static_cast<void (*)(CommonDialog *, CampDataBaseManager *, int, int, int)>(&CommonDialog_createExpLvUpWin));
