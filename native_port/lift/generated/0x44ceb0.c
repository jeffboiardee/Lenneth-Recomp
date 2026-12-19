#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Init @ 0x44ceb0

/* CWinGems_Init() */

void __thiscall CWinGems_Init(CWinGems *self)

{
  undefined *puVar1;
  CSprSSBP *pCVar2;
  StInfoSSAE *pSVar3;
  CSSBPManager *pCVar4;
  long lVar5;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc35b8, 0, 8);
  lVar5 = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x11c) = 0x3f800000;
  pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
  while( true ) {
    if (pCVar4 == (CSSBPManager *)0x0) {
      pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0044cf70 to 0044cf73 has its CatchHandler @ 0044d010 */
      CSSBPManager_CSSBPManager(pCVar4);
      *(CSSBPManager **)puVar1 = pCVar4;
    }
    pCVar2 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,2);
    pSVar3 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar2,"btl_crystal_l",1000,(Node *)0x0);
    *(StInfoSSAE **)(((unsigned char *)self) + lVar5) = pSVar3;
    CSprSSBP_StInfoSSAE_AddAnime(pSVar3,"anime_1",0);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + lVar5),false);
    CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + lVar5),false);
    pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
    if (pCVar4 == (CSSBPManager *)0x0) {
      pCVar4 = (CSSBPManager *)(lift_new(0x2e0));
                    /* try { // try from 0044cfd0 to 0044cfd3 has its CatchHandler @ 0044d00c */
      CSSBPManager_CSSBPManager(pCVar4);
      *(CSSBPManager **)puVar1 = pCVar4;
    }
    pCVar2 = (CSprSSBP *)CSSBPManager_GetSSBP(pCVar4,2);
    pSVar3 = (StInfoSSAE *)CSprSSBP_CreateSSAE(pCVar2,"btl_crystal_s",1000,(Node *)0x0);
    *(StInfoSSAE **)(((unsigned char *)self) + lVar5 + 0x50) = pSVar3;
    CSprSSBP_StInfoSSAE_AddAnime(pSVar3,"anime_1",0);
    CSprSSBP_StInfoSSAE_SetDisp(*(StInfoSSAE **)(((unsigned char *)self) + lVar5 + 0x50),false);
    CSprSSBP_StInfoSSAE_Play(*(StInfoSSAE **)(((unsigned char *)self) + lVar5 + 0x50),false);
    lVar5 = lVar5 + 8;
    if (lVar5 == 0x50) break;
    pCVar4 = (CSSBPManager *)(*(CSSBPManager **)puVar1);
  }
  *(undefined8 *)(((unsigned char *)self) + 0xd8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xd0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xe0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 200) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xc0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xa0) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0xf0) = 0x101010101010101;
  *(undefined8 *)(((unsigned char *)self) + 0xf8) = 0x101010101010101;
  *(undefined4 *)(((unsigned char *)self) + 0x100) = 0x1010101;
  return;
}


static lift_fn_register lift_reg_CWinGems_Init(0x34ceb0UL, (void *)static_cast<void (*)(CWinGems *)>(&CWinGems_Init));
