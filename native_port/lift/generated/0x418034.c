#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleScene @ 0x418034

/* TitleScene_TitleScene() */

void __thiscall TitleScene_TitleScene(TitleScene *self)

{
  undefined8 *puVar1;
  undefined *puVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *puVar5;
  int iVar6;
  CPSApp *this_00;
  CVPDataBase *pCVar7;
  
  *(undefined4 *)(((unsigned char *)self) + 0x10) = 0;
  puVar2 = (decltype(puVar2))lift_load(&PTR_vtable_00bc50a8, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 0x20) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x24) = 0x0;
  *(undefined **)self = puVar2 + 0x10;
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc55e0, 0, 8) & 1) == 0) &&
     (iVar6 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc55e0, 0, 8)), puVar2 = (decltype(puVar2))lift_load(&PTR_singleton_00bc0350, 0, 8),
     iVar6 != 0)) {
    puVar1 = (undefined8 *)((*(unsigned char **)&PTR_singleton_00bc0350) + 0x174);
    (*(unsigned char **)&PTR_singleton_00bc0350)[0x170] = 0;
    *(undefined8 *)(puVar2 + 0x168) = 0;
    *(undefined8 *)(puVar2 + 0x17c) = 0;
    *puVar1 = (undefined8)(0);
    *(undefined8 *)(puVar2 + 0x18c) = 0;
    *(undefined8 *)(puVar2 + 0x184) = 0;
    *(undefined8 *)(puVar2 + 0x1a0) = 0;
    *(undefined8 *)(puVar2 + 0x198) = 0;
    *(undefined8 *)(puVar2 + 0x1b0) = 0;
    *(undefined8 *)(puVar2 + 0x1a8) = 0;
    puVar2[0x1b8] = 0;
    *(undefined8 *)(puVar2 + 0x1c4) = 0;
    *(undefined8 *)(puVar2 + 0x1bc) = 0;
    *(undefined8 *)(puVar2 + 0x1d4) = 0;
    *(undefined8 *)(puVar2 + 0x1cc) = 0;
    *(undefined8 *)(puVar2 + 0x1e8) = 0;
    *(undefined8 *)(puVar2 + 0x1e0) = 0;
    *(undefined8 *)(puVar2 + 0x1f8) = 0;
    *(undefined8 *)(puVar2 + 0x1f0) = 0;
    puVar2[0x200] = 0;
    *(undefined8 *)(puVar2 + 0x20c) = 0;
    *(undefined8 *)(puVar2 + 0x204) = 0;
    *(undefined8 *)(puVar2 + 0x21c) = 0;
    *(undefined8 *)(puVar2 + 0x214) = 0;
    *(undefined8 *)(puVar2 + 0x230) = 0;
    *(undefined8 *)(puVar2 + 0x228) = 0;
    *(undefined8 *)(puVar2 + 0x240) = 0;
    *(undefined8 *)(puVar2 + 0x238) = 0;
    puVar2[0x248] = 0;
    *(undefined8 *)(puVar2 + 0x264) = 0;
    *(undefined8 *)(puVar2 + 0x25c) = 0;
    *(undefined8 *)(puVar2 + 0x254) = 0;
    *(undefined8 *)(puVar2 + 0x24c) = 0;
    *(undefined8 *)(puVar2 + 0x278) = 0;
    *(undefined8 *)(puVar2 + 0x270) = 0;
    *(undefined8 *)(puVar2 + 0x288) = 0;
    *(undefined8 *)(puVar2 + 0x280) = 0;
    puVar2[0x290] = 0;
    *(undefined8 *)(puVar2 + 0x29c) = 0;
    *(undefined8 *)(puVar2 + 0x294) = 0;
    *(undefined8 *)(puVar2 + 0x2ac) = 0;
    *(undefined8 *)(puVar2 + 0x2a4) = 0;
    *(undefined8 *)(puVar2 + 0x2c0) = 0;
    *(undefined8 *)(puVar2 + 0x2b8) = 0;
    *(undefined8 *)(puVar2 + 0x2d0) = 0;
    *(undefined8 *)(puVar2 + 0x2c8) = 0;
    puVar2[0x2d8] = 0;
    *(undefined8 *)(puVar2 + 0x2e4) = 0;
    *(undefined8 *)(puVar2 + 0x2dc) = 0;
    *(undefined8 *)(puVar2 + 0x2f4) = 0;
    *(undefined8 *)(puVar2 + 0x2ec) = 0;
    *(undefined8 *)(puVar2 + 0x308) = 0;
    *(undefined8 *)(puVar2 + 0x300) = 0;
    *(undefined8 *)(puVar2 + 0x318) = 0;
    *(undefined8 *)(puVar2 + 0x310) = 0;
    puVar2[800] = 0;
    *(undefined8 *)(puVar2 + 0x32c) = 0;
    *(undefined8 *)(puVar2 + 0x324) = 0;
    *(undefined8 *)(puVar2 + 0x33c) = 0;
    *(undefined8 *)(puVar2 + 0x334) = 0;
    *(undefined8 *)(puVar2 + 0x360) = 0;
    *(undefined8 *)(puVar2 + 0x358) = 0;
    *(undefined8 *)(puVar2 + 0x350) = 0;
    *(undefined8 *)(puVar2 + 0x348) = 0;
    puVar2[0x368] = 0;
    *(undefined8 *)(puVar2 + 900) = 0;
    *(undefined8 *)(puVar2 + 0x37c) = 0;
    *(undefined8 *)(puVar2 + 0x374) = 0;
    *(undefined8 *)(puVar2 + 0x36c) = 0;
    puVar2[0x3b0] = 0;
    *(undefined8 *)(puVar2 + 0x398) = 0;
    *(undefined8 *)(puVar2 + 0x390) = 0;
    *(undefined8 *)(puVar2 + 0x3a8) = 0;
    *(undefined8 *)(puVar2 + 0x3a0) = 0;
    *(undefined8 *)(puVar2 + 0x3cc) = 0;
    *(undefined8 *)(puVar2 + 0x3c4) = 0;
    *(undefined8 *)(puVar2 + 0x3bc) = 0;
    *(undefined8 *)(puVar2 + 0x3b4) = 0;
    *(undefined8 *)(puVar2 + 0x3f0) = 0;
    *(undefined8 *)(puVar2 + 1000) = 0;
    *(undefined8 *)(puVar2 + 0x3e0) = 0;
    *(undefined8 *)(puVar2 + 0x3d8) = 0;
    puVar2[0x3f8] = 0;
    *(undefined8 *)(puVar2 + 0x414) = 0;
    *(undefined8 *)(puVar2 + 0x40c) = 0;
    *(undefined8 *)(puVar2 + 0x404) = 0;
    *(undefined8 *)(puVar2 + 0x3fc) = 0;
    puVar2[0x440] = 0;
    *(undefined8 *)(puVar2 + 0x438) = 0;
    *(undefined8 *)(puVar2 + 0x430) = 0;
    *(undefined8 *)(puVar2 + 0x428) = 0;
    *(undefined8 *)(puVar2 + 0x420) = 0;
    *(undefined8 *)(puVar2 + 0x44c) = 0;
    *(undefined8 *)(puVar2 + 0x444) = 0;
    *(undefined8 *)(puVar2 + 0x45c) = 0;
    *(undefined8 *)(puVar2 + 0x454) = 0;
    *(undefined8 *)(puVar2 + 0x470) = 0;
    *(undefined8 *)(puVar2 + 0x468) = 0;
    *(undefined8 *)(puVar2 + 0x480) = 0;
    *(undefined8 *)(puVar2 + 0x478) = 0;
    puVar2[0x488] = 0;
    *(undefined8 *)(puVar2 + 0x4a4) = 0;
    *(undefined8 *)(puVar2 + 0x49c) = 0;
    *(undefined8 *)(puVar2 + 0x494) = 0;
    *(undefined8 *)(puVar2 + 0x48c) = 0;
    puVar2[0x4d0] = 0;
    *(undefined8 *)(puVar2 + 0x4c8) = 0;
    *(undefined8 *)(puVar2 + 0x4c0) = 0;
    *(undefined8 *)(puVar2 + 0x4b8) = 0;
    *(undefined8 *)(puVar2 + 0x4b0) = 0;
    *(undefined8 *)(puVar2 + 0x4ec) = 0;
    *(undefined8 *)(puVar2 + 0x4e4) = 0;
    *(undefined8 *)(puVar2 + 0x4dc) = 0;
    *(undefined8 *)(puVar2 + 0x4d4) = 0;
    *(undefined8 *)(puVar2 + 0x510) = 0;
    *(undefined8 *)(puVar2 + 0x508) = 0;
    *(undefined8 *)(puVar2 + 0x500) = 0;
    *(undefined8 *)(puVar2 + 0x4f8) = 0;
    puVar2[0x518] = 0;
    *(undefined8 *)(puVar2 + 0x534) = 0;
    *(undefined8 *)(puVar2 + 0x52c) = 0;
    *(undefined8 *)(puVar2 + 0x524) = 0;
    *(undefined8 *)(puVar2 + 0x51c) = 0;
    puVar2[0x560] = 0;
    *(undefined8 *)(puVar2 + 0x558) = 0;
    *(undefined8 *)(puVar2 + 0x550) = 0;
    *(undefined8 *)(puVar2 + 0x548) = 0;
    *(undefined8 *)(puVar2 + 0x540) = 0;
    *(undefined8 *)(puVar2 + 0x57c) = 0;
    *(undefined8 *)(puVar2 + 0x574) = 0;
    *(undefined8 *)(puVar2 + 0x56c) = 0;
    *(undefined8 *)(puVar2 + 0x564) = 0;
    *(undefined8 *)(puVar2 + 0x5a0) = 0;
    *(undefined8 *)(puVar2 + 0x598) = 0;
    *(undefined8 *)(puVar2 + 0x590) = 0;
    *(undefined8 *)(puVar2 + 0x588) = 0;
    puVar2[0x5a8] = 0;
    *(undefined8 *)(puVar2 + 0x5c4) = 0;
    *(undefined8 *)(puVar2 + 0x5bc) = 0;
    *(undefined8 *)(puVar2 + 0x5b4) = 0;
    *(undefined8 *)(puVar2 + 0x5ac) = 0;
    puVar2[0x5f0] = 0;
    *(undefined8 *)(puVar2 + 0x5e8) = 0;
    *(undefined8 *)(puVar2 + 0x5e0) = 0;
    *(undefined8 *)(puVar2 + 0x5d8) = 0;
    *(undefined8 *)(puVar2 + 0x5d0) = 0;
    *(undefined8 *)(puVar2 + 0x60c) = 0;
    *(undefined8 *)(puVar2 + 0x604) = 0;
    *(undefined8 *)(puVar2 + 0x5fc) = 0;
    *(undefined8 *)(puVar2 + 0x5f4) = 0;
    *(undefined8 *)(puVar2 + 0x630) = 0;
    *(undefined8 *)(puVar2 + 0x628) = 0;
    *(undefined8 *)(puVar2 + 0x620) = 0;
    *(undefined8 *)(puVar2 + 0x618) = 0;
    puVar2[0x638] = 0;
    *(undefined8 *)(puVar2 + 0x654) = 0;
    *(undefined8 *)(puVar2 + 0x64c) = 0;
    *(undefined8 *)(puVar2 + 0x644) = 0;
    *(undefined8 *)(puVar2 + 0x63c) = 0;
    puVar2[0x680] = 0;
    *(undefined8 *)(puVar2 + 0x678) = 0;
    *(undefined8 *)(puVar2 + 0x670) = 0;
    *(undefined8 *)(puVar2 + 0x668) = 0;
    *(undefined8 *)(puVar2 + 0x660) = 0;
    *(undefined8 *)(puVar2 + 0x69c) = 0;
    *(undefined8 *)(puVar2 + 0x694) = 0;
    *(undefined8 *)(puVar2 + 0x68c) = 0;
    *(undefined8 *)(puVar2 + 0x684) = 0;
    *(undefined8 *)(puVar2 + 0x6c0) = 0;
    *(undefined8 *)(puVar2 + 0x6b8) = 0;
    *(undefined8 *)(puVar2 + 0x6b0) = 0;
    *(undefined8 *)(puVar2 + 0x6a8) = 0;
    puVar2[0x6c8] = 0;
    *(undefined8 *)(puVar2 + 0x6e4) = 0;
    *(undefined8 *)(puVar2 + 0x6dc) = 0;
    *(undefined8 *)(puVar2 + 0x6d4) = 0;
    *(undefined8 *)(puVar2 + 0x6cc) = 0;
    *(undefined8 *)(puVar2 + 0x708) = 0;
    *(undefined8 *)(puVar2 + 0x700) = 0;
    *(undefined8 *)(puVar2 + 0x6f8) = 0;
    *(undefined8 *)(puVar2 + 0x6f0) = 0;
    puVar2[0x7a0] = 0;
    lift_cxa_atexit(lift_load(&PTR__Lib_CRISoundManager_00bc4658, 0, 8),puVar2,&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc55e0, 0, 8));
  }
                    /* try { // try from 00418078 to 0041809f has its CatchHandler @ 00418858 */
  fine_lib_Lib_CRISoundManager_stopBGM((Lib_CRISoundManager *)lift_load(&PTR_singleton_00bc0350, 0, 8),0);
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar7 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar7 == (CVPDataBase *)0x0) {
    pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004180a4 to 004180a7 has its CatchHandler @ 00418840 */
    CVPDataBase_CVPDataBase(pCVar7);
    *(CVPDataBase **)puVar2 = pCVar7;
  }
                    /* try { // try from 004180ac to 004180c7 has its CatchHandler @ 00418858 */
  CVPDataBase_setIsLockEnemyHit(pCVar7,false);
  pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  if (pCVar7 == (CVPDataBase *)0x0) {
    pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004180cc to 004180cf has its CatchHandler @ 0041883c */
    CVPDataBase_CVPDataBase(pCVar7);
    *(CVPDataBase **)puVar2 = pCVar7;
  }
                    /* try { // try from 004180d4 to 0041816f has its CatchHandler @ 00418858 */
  CVPDataBase_setIsSkipCampBattleVoice(pCVar7,false);
  puVar5 = (decltype(puVar5))lift_load(&PTR_vtable_00bc4a28, 0, 8);
  puVar4 = (decltype(puVar4))lift_load(&PTR_singleton_00bc2ca8, 0, 8);
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc2ca8, 0, 8) & 1) == 0) &&
     (iVar6 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc21c0, 0, 8),
     iVar6 != 0)) {
    *(undefined **)lift_load(&PTR_singleton_00bc21c0, 0, 8) = puVar5 + 0x10;
    *(undefined4 *)(puVar3 + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar3 + 8) = 0;
    *(undefined8 *)(puVar3 + 0x10) = 0;
    *(undefined2 *)(puVar3 + 0x18) = 0;
    *(undefined8 *)(puVar3 + 0x26) = 0;
    *(undefined8 *)(puVar3 + 0x1e) = 0;
    *(undefined8 *)(puVar3 + 0x36) = 0;
    *(undefined8 *)(puVar3 + 0x2e) = 0;
    *(undefined8 *)(puVar3 + 0x46) = 0;
    *(undefined8 *)(puVar3 + 0x3e) = 0;
    *(undefined4 *)(puVar3 + 0x4d) = 0;
    *(undefined8 *)(puVar3 + 0x60) = 0;
    *(undefined8 *)(puVar3 + 0x58) = 0;
    *(undefined8 *)(puVar3 + 0x70) = 0;
    *(undefined8 *)(puVar3 + 0x68) = 0;
    *(undefined8 *)(puVar3 + 0x80) = 0;
    *(undefined8 *)(puVar3 + 0x78) = 0;
    puVar3[0x88] = 0;
    *(undefined4 *)(puVar3 + 0x90) = 0;
    *(undefined8 *)(puVar3 + 0xb0) = 0;
    *(undefined8 *)(puVar3 + 0xa8) = 0;
    *(undefined8 *)(puVar3 + 0xc0) = 0;
    *(undefined8 *)(puVar3 + 0xb8) = 0;
    *(undefined8 *)(puVar3 + 0xd0) = 0;
    *(undefined8 *)(puVar3 + 200) = 0;
    *(undefined8 *)(puVar3 + 0xe0) = 0;
    *(undefined8 *)(puVar3 + 0xd8) = 0;
    *(undefined8 *)(puVar3 + 0xeb) = 0;
    *(undefined8 *)(puVar3 + 0xe3) = 0;
    *(undefined8 *)(puVar3 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar3 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar3 + 0x100) = 0;
    *(undefined8 *)(puVar3 + 0xf8) = 0;
    *(undefined8 *)(puVar3 + 0x14c) = 0;
    *(undefined8 *)(puVar3 + 0x144) = 0;
    *(undefined8 *)(puVar3 + 0x130) = 0;
    *(undefined8 *)(puVar3 + 0x128) = 0;
    *(undefined8 *)(puVar3 + 0x140) = 0;
    *(undefined8 *)(puVar3 + 0x138) = 0;
    *(undefined8 *)(puVar3 + 0x110) = 0;
    *(undefined8 *)(puVar3 + 0x108) = 0;
    *(undefined8 *)(puVar3 + 0x120) = 0;
    *(undefined8 *)(puVar3 + 0x118) = 0;
    *(undefined8 *)(puVar3 + 0x154) = 0xc;
    puVar3[0x15c] = 0;
    *(undefined4 *)(puVar3 + 0x15d) = 0x101;
    *(undefined8 *)(puVar3 + 0x164) = 0;
    *(undefined8 *)(puVar3 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),puVar3,&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc21c0, 0, 8);
  VirtualPad_setLockPadMode((VirtualPad *)lift_load(&PTR_singleton_00bc21c0, 0, 8),false);
  if (((*puVar4 & 1) == 0) && (iVar6 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), iVar6 != 0)) {
    *(undefined4 *)(puVar3 + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar3 + 8) = 0;
    *(undefined8 *)(puVar3 + 0x10) = 0;
    *(undefined2 *)(puVar3 + 0x18) = 0;
    puVar3[0x88] = 0;
    *(undefined4 *)(puVar3 + 0x90) = 0;
    *(undefined **)puVar3 = puVar5 + 0x10;
    *(undefined8 *)(puVar3 + 0x26) = 0;
    *(undefined8 *)(puVar3 + 0x1e) = 0;
    *(undefined8 *)(puVar3 + 0x36) = 0;
    *(undefined8 *)(puVar3 + 0x2e) = 0;
    *(undefined8 *)(puVar3 + 0x46) = 0;
    *(undefined8 *)(puVar3 + 0x3e) = 0;
    *(undefined4 *)(puVar3 + 0x4d) = 0;
    *(undefined8 *)(puVar3 + 0x60) = 0;
    *(undefined8 *)(puVar3 + 0x58) = 0;
    *(undefined8 *)(puVar3 + 0x70) = 0;
    *(undefined8 *)(puVar3 + 0x68) = 0;
    *(undefined8 *)(puVar3 + 0x80) = 0;
    *(undefined8 *)(puVar3 + 0x78) = 0;
    *(undefined8 *)(puVar3 + 0xb0) = 0;
    *(undefined8 *)(puVar3 + 0xa8) = 0;
    *(undefined8 *)(puVar3 + 0xc0) = 0;
    *(undefined8 *)(puVar3 + 0xb8) = 0;
    *(undefined8 *)(puVar3 + 0xd0) = 0;
    *(undefined8 *)(puVar3 + 200) = 0;
    *(undefined8 *)(puVar3 + 0xe0) = 0;
    *(undefined8 *)(puVar3 + 0xd8) = 0;
    *(undefined8 *)(puVar3 + 0xeb) = 0;
    *(undefined8 *)(puVar3 + 0xe3) = 0;
    *(undefined8 *)(puVar3 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar3 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar3 + 0x100) = 0;
    *(undefined8 *)(puVar3 + 0xf8) = 0;
    *(undefined8 *)(puVar3 + 0x14c) = 0;
    *(undefined8 *)(puVar3 + 0x144) = 0;
    *(undefined8 *)(puVar3 + 0x130) = 0;
    *(undefined8 *)(puVar3 + 0x128) = 0;
    *(undefined8 *)(puVar3 + 0x140) = 0;
    *(undefined8 *)(puVar3 + 0x138) = 0;
    *(undefined8 *)(puVar3 + 0x110) = 0;
    *(undefined8 *)(puVar3 + 0x108) = 0;
    *(undefined8 *)(puVar3 + 0x120) = 0;
    *(undefined8 *)(puVar3 + 0x118) = 0;
    *(undefined8 *)(puVar3 + 0x154) = 0xc;
    puVar3[0x15c] = 0;
    *(undefined4 *)(puVar3 + 0x15d) = 0x101;
    *(undefined8 *)(puVar3 + 0x164) = 0;
    *(undefined8 *)(puVar3 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),puVar3,&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc21c0, 0, 8);
  VirtualPad_setPadMode((VirtualPad *)lift_load(&PTR_singleton_00bc21c0, 0, 8),0);
  if (((*puVar4 & 1) == 0) && (iVar6 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), iVar6 != 0)) {
    *(undefined4 *)(puVar3 + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar3 + 8) = 0;
    *(undefined8 *)(puVar3 + 0x10) = 0;
    *(undefined2 *)(puVar3 + 0x18) = 0;
    puVar3[0x88] = 0;
    *(undefined4 *)(puVar3 + 0x90) = 0;
    *(undefined **)puVar3 = puVar5 + 0x10;
    *(undefined8 *)(puVar3 + 0x26) = 0;
    *(undefined8 *)(puVar3 + 0x1e) = 0;
    *(undefined8 *)(puVar3 + 0x36) = 0;
    *(undefined8 *)(puVar3 + 0x2e) = 0;
    *(undefined8 *)(puVar3 + 0x46) = 0;
    *(undefined8 *)(puVar3 + 0x3e) = 0;
    *(undefined4 *)(puVar3 + 0x4d) = 0;
    *(undefined8 *)(puVar3 + 0x60) = 0;
    *(undefined8 *)(puVar3 + 0x58) = 0;
    *(undefined8 *)(puVar3 + 0x70) = 0;
    *(undefined8 *)(puVar3 + 0x68) = 0;
    *(undefined8 *)(puVar3 + 0x80) = 0;
    *(undefined8 *)(puVar3 + 0x78) = 0;
    *(undefined8 *)(puVar3 + 0xb0) = 0;
    *(undefined8 *)(puVar3 + 0xa8) = 0;
    *(undefined8 *)(puVar3 + 0xc0) = 0;
    *(undefined8 *)(puVar3 + 0xb8) = 0;
    *(undefined8 *)(puVar3 + 0xd0) = 0;
    *(undefined8 *)(puVar3 + 200) = 0;
    *(undefined8 *)(puVar3 + 0xe0) = 0;
    *(undefined8 *)(puVar3 + 0xd8) = 0;
    *(undefined8 *)(puVar3 + 0xeb) = 0;
    *(undefined8 *)(puVar3 + 0xe3) = 0;
    *(undefined8 *)(puVar3 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar3 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar3 + 0x100) = 0;
    *(undefined8 *)(puVar3 + 0xf8) = 0;
    *(undefined8 *)(puVar3 + 0x14c) = 0;
    *(undefined8 *)(puVar3 + 0x144) = 0;
    *(undefined8 *)(puVar3 + 0x130) = 0;
    *(undefined8 *)(puVar3 + 0x128) = 0;
    *(undefined8 *)(puVar3 + 0x140) = 0;
    *(undefined8 *)(puVar3 + 0x138) = 0;
    *(undefined8 *)(puVar3 + 0x110) = 0;
    *(undefined8 *)(puVar3 + 0x108) = 0;
    *(undefined8 *)(puVar3 + 0x120) = 0;
    *(undefined8 *)(puVar3 + 0x118) = 0;
    *(undefined8 *)(puVar3 + 0x154) = 0xc;
    puVar3[0x15c] = 0;
    *(undefined4 *)(puVar3 + 0x15d) = 0x101;
    *(undefined8 *)(puVar3 + 0x164) = 0;
    *(undefined8 *)(puVar3 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),puVar3,&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
  }
  puVar3 = (decltype(puVar3))lift_load(&PTR_singleton_00bc21c0, 0, 8);
  VirtualPad_setEnablePadCtrl((VirtualPad *)lift_load(&PTR_singleton_00bc21c0, 0, 8),0,false);
  if (((*puVar4 & 1) == 0) && (iVar6 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc2ca8, 0, 8)), iVar6 != 0)) {
    *(undefined4 *)(puVar3 + 0x1a) = 0x80808080;
    *(undefined8 *)(puVar3 + 8) = 0;
    *(undefined8 *)(puVar3 + 0x10) = 0;
    *(undefined2 *)(puVar3 + 0x18) = 0;
    puVar3[0x88] = 0;
    *(undefined4 *)(puVar3 + 0x90) = 0;
    *(undefined **)puVar3 = puVar5 + 0x10;
    *(undefined8 *)(puVar3 + 0x26) = 0;
    *(undefined8 *)(puVar3 + 0x1e) = 0;
    *(undefined8 *)(puVar3 + 0x36) = 0;
    *(undefined8 *)(puVar3 + 0x2e) = 0;
    *(undefined8 *)(puVar3 + 0x46) = 0;
    *(undefined8 *)(puVar3 + 0x3e) = 0;
    *(undefined4 *)(puVar3 + 0x4d) = 0;
    *(undefined8 *)(puVar3 + 0x60) = 0;
    *(undefined8 *)(puVar3 + 0x58) = 0;
    *(undefined8 *)(puVar3 + 0x70) = 0;
    *(undefined8 *)(puVar3 + 0x68) = 0;
    *(undefined8 *)(puVar3 + 0x80) = 0;
    *(undefined8 *)(puVar3 + 0x78) = 0;
    *(undefined8 *)(puVar3 + 0xb0) = 0;
    *(undefined8 *)(puVar3 + 0xa8) = 0;
    *(undefined8 *)(puVar3 + 0xc0) = 0;
    *(undefined8 *)(puVar3 + 0xb8) = 0;
    *(undefined8 *)(puVar3 + 0xd0) = 0;
    *(undefined8 *)(puVar3 + 200) = 0;
    *(undefined8 *)(puVar3 + 0xe0) = 0;
    *(undefined8 *)(puVar3 + 0xd8) = 0;
    *(undefined8 *)(puVar3 + 0xeb) = 0;
    *(undefined8 *)(puVar3 + 0xe3) = 0;
    *(undefined8 *)(puVar3 + 0x9c) = 0x43f0000043f00000;
    *(undefined8 *)(puVar3 + 0x94) = 0x43f0000043f00000;
    *(undefined8 *)(puVar3 + 0x100) = 0;
    *(undefined8 *)(puVar3 + 0xf8) = 0;
    *(undefined8 *)(puVar3 + 0x14c) = 0;
    *(undefined8 *)(puVar3 + 0x144) = 0;
    *(undefined8 *)(puVar3 + 0x130) = 0;
    *(undefined8 *)(puVar3 + 0x128) = 0;
    *(undefined8 *)(puVar3 + 0x140) = 0;
    *(undefined8 *)(puVar3 + 0x138) = 0;
    *(undefined8 *)(puVar3 + 0x110) = 0;
    *(undefined8 *)(puVar3 + 0x108) = 0;
    *(undefined8 *)(puVar3 + 0x120) = 0;
    *(undefined8 *)(puVar3 + 0x118) = 0;
    *(undefined8 *)(puVar3 + 0x154) = 0xc;
    puVar3[0x15c] = 0;
    *(undefined4 *)(puVar3 + 0x15d) = 0x101;
    *(undefined8 *)(puVar3 + 0x164) = 0;
    *(undefined8 *)(puVar3 + 0x16c) = 0;
    lift_cxa_atexit(lift_load(&PTR__VirtualPad_00bc2cc0, 0, 8),puVar3,&PTR_LOOP_00b784e0);
    __cxa_guard_release(lift_load(&PTR_singleton_00bc2ca8, 0, 8));
  }
  VirtualPad_setDispCtrl((VirtualPad *)lift_load(&PTR_singleton_00bc21c0, 0, 8),false);
  pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  if (pCVar7 == (CVPDataBase *)0x0) {
    pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00418174 to 00418177 has its CatchHandler @ 00418838 */
    CVPDataBase_CVPDataBase(pCVar7);
    *(CVPDataBase **)puVar2 = pCVar7;
  }
                    /* try { // try from 0041817c to 00418197 has its CatchHandler @ 00418858 */
  CVPDataBase_setIsEndTitleEndFlag(pCVar7,false);
  pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  if (pCVar7 == (CVPDataBase *)0x0) {
    pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0041819c to 0041819f has its CatchHandler @ 00418834 */
    CVPDataBase_CVPDataBase(pCVar7);
    *(CVPDataBase **)puVar2 = pCVar7;
  }
                    /* try { // try from 004181a4 to 004181bf has its CatchHandler @ 00418858 */
  CVPDataBase_setSkipFieldFadeIn(pCVar7,false);
  pCVar7 = (CVPDataBase *)(*(CVPDataBase **)puVar2);
  if (pCVar7 == (CVPDataBase *)0x0) {
    pCVar7 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004181c4 to 004181c7 has its CatchHandler @ 00418830 */
    CVPDataBase_CVPDataBase(pCVar7);
    *(CVPDataBase **)puVar2 = pCVar7;
  }
                    /* try { // try from 004181cc to 004181df has its CatchHandler @ 00418858 */
  CVPDataBase_setIsMuteSe(pCVar7,false);
  this_00 = (CPSApp *)(lift_new(0x10));
  *(undefined8 *)this_00 = 0;
  *(undefined8 *)(((unsigned char *)this_00) + 8) = 0;
                    /* try { // try from 004181e8 to 004181eb has its CatchHandler @ 00418844 */
  CPSApp_CPSApp(this_00);
  *(undefined **)this_00 = (*(unsigned char **)&PTR_vtable_00bc28f0) + 0x10;
  *(CPSApp **)(((unsigned char *)self) + 0x18) = this_00;
  return;
}


static lift_fn_register lift_reg_TitleScene_TitleScene(0x318034UL, (void *)static_cast<void (*)(TitleScene *)>(&TitleScene_TitleScene));
