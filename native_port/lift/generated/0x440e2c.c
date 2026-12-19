#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Draw @ 0x440e2c

/* CMenuTitle_Draw() */

void __thiscall CMenuTitle_Draw(CMenuTitle *self)

{
  long *plVar1;
  long *plVar2;
  long *plVar3;
  long *plVar4;
  long *plVar5;
  long *plVar6;
  long *plVar7;
  long *plVar8;
  long *plVar9;
  undefined *puVar10;
  uint uVar11;
  ulong uVar12;
  CVPDataBase *pCVar13;
  
  puVar10 = (decltype(puVar10))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  pCVar13 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar13 == (CVPDataBase *)0x0) {
    pCVar13 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440e68 to 00440e6b has its CatchHandler @ 0044109c */
    CVPDataBase_CVPDataBase(pCVar13);
    *(CVPDataBase **)puVar10 = pCVar13;
  }
  uVar12 = (decltype(uVar12))CVPDataBase_getOpeningMovieFlag(pCVar13);
  if ((uVar12 & 1) == 0) {
    plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x70));
    plVar1 = (long *)(*(long **)(((unsigned char *)self) + 0x88));
    plVar6 = (long *)(*(long **)(((unsigned char *)self) + 0x90));
    plVar2 = (long *)(*(long **)(((unsigned char *)self) + 0x98));
    plVar7 = (long *)(*(long **)(((unsigned char *)self) + 0xa0));
    plVar3 = (long *)(*(long **)(((unsigned char *)self) + 0xa8));
    plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0xb0));
    plVar4 = (long *)(*(long **)(((unsigned char *)self) + 0x78));
    plVar9 = (long *)(*(long **)(((unsigned char *)self) + 0x80));
    if (*(long **)(((unsigned char *)self) + 0x68) != (long *)0x0) {
      lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x68) + 0x20), *(long **)(((unsigned char *)self) + 0x68));
    }
    if (plVar5 != (long *)0x0) {
      lift_icall((void *)(*plVar5 + 0x20), plVar5);
    }
    if (plVar1 != (long *)0x0) {
      lift_icall((void *)(*plVar1 + 0x20), plVar1);
    }
    if (plVar6 != (long *)0x0) {
      lift_icall((void *)(*plVar6 + 0x20), plVar6);
    }
    if (plVar2 != (long *)0x0) {
      lift_icall((void *)(*plVar2 + 0x20), plVar2);
    }
    if (plVar7 != (long *)0x0) {
      lift_icall((void *)(*plVar7 + 0x20), plVar7);
    }
    if (plVar3 != (long *)0x0) {
      lift_icall((void *)(*plVar3 + 0x20), plVar3);
    }
    if (plVar8 != (long *)0x0) {
      lift_icall((void *)(*plVar8 + 0x20), plVar8);
    }
    if (plVar9 != (long *)0x0) {
      lift_icall((void *)(*plVar9 + 0x20), plVar9);
    }
    if (plVar4 != (long *)0x0) {
      lift_icall((void *)(*plVar4 + 0x20), plVar4);
    }
    puVar10 = (decltype(puVar10))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
    if (*(StInfoSSAE **)(((unsigned char *)self) + 0x118) != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x118),*(float *)(((unsigned char *)self) + 0x114));
    }
    if (*(StInfoSSAE **)(((unsigned char *)self) + 0x120) != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x120),*(float *)(((unsigned char *)self) + 0x114));
    }
    if (*(StInfoSSAE **)(((unsigned char *)self) + 0x128) != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x128),*(float *)(((unsigned char *)self) + 0x114));
    }
    if (*(StInfoSSAE **)(((unsigned char *)self) + 0x130) != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x130),*(float *)(((unsigned char *)self) + 0x114));
    }
    if (*(StInfoSSAE **)(((unsigned char *)self) + 0x138) != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x138),*(float *)(((unsigned char *)self) + 0x114));
    }
    if (*(StInfoSSAE **)(((unsigned char *)self) + 0x140) != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x140),*(float *)(((unsigned char *)self) + 0x114));
    }
    if (*(StInfoSSAE **)(((unsigned char *)self) + 0x150) != (StInfoSSAE *)0x0) {
      CSprSSBP_StInfoSSAE_SetAlpha(*(StInfoSSAE **)(((unsigned char *)self) + 0x150),*(float *)(((unsigned char *)self) + 0x114));
    }
    pCVar13 = (CVPDataBase *)(*(CVPDataBase **)puVar10);
    if (pCVar13 == (CVPDataBase *)0x0) {
      pCVar13 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00440fe0 to 00440fe3 has its CatchHandler @ 00441098 */
      CVPDataBase_CVPDataBase(pCVar13);
      *(CVPDataBase **)puVar10 = pCVar13;
    }
    uVar12 = (decltype(uVar12))CVPDataBase_getPrologFlag(pCVar13);
    if ((uVar12 & 1) == 0) {
      pCVar13 = (CVPDataBase *)(*(CVPDataBase **)puVar10);
      if (pCVar13 == (CVPDataBase *)0x0) {
        pCVar13 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441024 to 00441027 has its CatchHandler @ 00441094 */
        CVPDataBase_CVPDataBase(pCVar13);
        *(CVPDataBase **)puVar10 = pCVar13;
      }
      uVar12 = (decltype(uVar12))CVPDataBase_getIsEndTitleEndFlag(pCVar13);
      if ((uVar12 & 1) == 0) {
        if (((unsigned char *)self)[0x108] == (unsigned char)0x0) {
          uVar11 = 0xffffffff;
        }
        else {
          uVar11 = (int)(*(float *)(((unsigned char *)self) + 0x114) * 255.0) | 0xffffff00;
        }
      }
      else {
        uVar11 = (uint)(*(float *)(((unsigned char *)self) + 0x114) * 255.0);
      }
      LiteDrawScreenFill_draw(uVar11);
      return;
    }
  }
  return;
}


static lift_fn_register lift_reg_CMenuTitle_Draw(0x340e2cUL, (void *)static_cast<void (*)(CMenuTitle *)>(&CMenuTitle_Draw));
