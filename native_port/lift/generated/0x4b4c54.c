#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// moveFunc @ 0x4b4c54

/* WARNING: Removing unreachable block (ram,0x004b4d3c) */
/* ScrollModule_moveFunc(float) */

void __thiscall ScrollModule_moveFunc(ScrollModule *self,float param_1)

{
  unsigned char SVar1;
  undefined *puVar2;
  bool bVar3;
  undefined2 *puVar4;
  StInfoSSAE *this_00;
  FLabel *this_01;
  long lVar5;
  ulong uVar6;
  ulong uVar7;
  FSprite *this_02;
  ulong uVar8;
  float fVar9;
  float fVar10;
  
  puVar2 = (decltype(puVar2))lift_load(&PTR_s_pInstance_00bc1f68, 0, 8);
  if (*(long *)lift_load(&PTR_s_pInstance_00bc1f68, 0, 8) == 0) {
    puVar4 = (undefined2 *)(lift_new(0x74));
    *puVar4 = 0;
    *(undefined1 *)(puVar4 + 1) = 0;
    *(undefined1 *)(puVar4 + 0x38) = 0;
    *(undefined8 *)(puVar4 + 2) = 0;
    *(undefined8 *)((long)puVar4 + 9) = 0;
    *(undefined8 *)(puVar4 + 0xe) = 0;
    *(undefined8 *)(puVar4 + 10) = 0;
    *(undefined8 *)(puVar4 + 0x16) = 0;
    *(undefined8 *)(puVar4 + 0x12) = 0;
    *(undefined8 *)(puVar4 + 0x1e) = 0;
    *(undefined8 *)(puVar4 + 0x1a) = 0;
    *(undefined8 *)((long)puVar4 + 0x47) = 0;
    *(undefined8 *)((long)puVar4 + 0x3f) = 0;
    *(undefined8 *)(puVar4 + 0x2c) = 0;
    *(undefined8 *)(puVar4 + 0x28) = 0;
    *(undefined8 *)(puVar4 + 0x34) = 0;
    *(undefined8 *)(puVar4 + 0x30) = 0;
    *(undefined2 **)puVar2 = puVar4;
    if (*(int *)(puVar4 + 0x34) == 0) goto LAB_004b4ce8;
LAB_004b4c8c:
    if (((unsigned char *)self)[0xfc] == (unsigned char)0x0) {
      SVar1 = ((unsigned char *)self)[0x103];
      goto joined_r0x004b4c9c;
    }
LAB_004b4cf8:
    param_1 = *(float *)(((unsigned char *)self) + 0xf4);
    *(unsigned char *)((char *)((unsigned char *)self) + 0x103) = 0x0;
    if (param_1 <= 0.0) {
      if (0.0 <= param_1) {
        param_1 = 0.0;
        *(unsigned char *)((char *)((unsigned char *)self) + 0xfc) = 0x0;
      }
      else {
        fVar9 = param_1 + *(float *)(((unsigned char *)self) + 0xf8);
        if (fVar9 <= 0.0) {
          param_1 = 0.0 - *(float *)(((unsigned char *)self) + 0xf8);
        }
        *(float *)(((unsigned char *)self) + 0xf4) = fVar9;
      }
    }
    else {
      fVar9 = param_1 - *(float *)(((unsigned char *)self) + 0xf8);
      if (0.0 <= fVar9) {
        param_1 = *(float *)(((unsigned char *)self) + 0xf8);
      }
      *(float *)(((unsigned char *)self) + 0xf4) = fVar9;
    }
  }
  else {
    if (*(int *)(*(long *)(*(unsigned char **)&PTR_s_pInstance_00bc1f68) + 0x68) != 0) goto LAB_004b4c8c;
LAB_004b4ce8:
    *(unsigned char *)((char *)((unsigned char *)self) + 0xfc) = 0x0;
    SVar1 = ((unsigned char *)self)[0x103];
joined_r0x004b4c9c:
    if (SVar1 != (unsigned char)0x0) goto LAB_004b4cf8;
  }
  fVar9 = *(float *)(((unsigned char *)self) + 0xdc);
  if (param_1 + fVar9 < 0.0) {
    if (fVar9 == 0.0) {
      *(unsigned char *)((char *)((unsigned char *)self) + 0xfc) = 0x0;
      param_1 = 0.0;
    }
    else {
      param_1 = -fVar9;
    }
  }
  fVar10 = *(float *)(((unsigned char *)self) + 0xe0);
  if (fVar10 < fVar9 + param_1) {
    if (fVar9 != fVar10) {
      param_1 = fVar10 - fVar9;
      SVar1 = ((unsigned char *)self)[0xfe];
      goto joined_r0x004b4da4;
    }
    *(unsigned char *)((char *)((unsigned char *)self) + 0xfc) = 0x0;
    param_1 = 0.0;
  }
  SVar1 = ((unsigned char *)self)[0xfe];
joined_r0x004b4da4:
  if (SVar1 == (unsigned char)0x0) {
    *(float *)(((unsigned char *)self) + 0xdc) = fVar9 + param_1;
    if ((*(long *)(((unsigned char *)self) + 0x20) != 0) && (*(long *)(((unsigned char *)self) + 0xa0) == 0)) {
      ScrollModule_setScrollBarPos(self,fVar9 + param_1);
    }
    lVar5 = *(long *)(((unsigned char *)self) + 0x48);
    if (*(long *)(((unsigned char *)self) + 0x50) != lVar5) {
      uVar6 = 0;
      uVar7 = 1;
      do {
        this_00 = (StInfoSSAE *)(*(StInfoSSAE **)(lVar5 + uVar6 * 8));
        CSprSSBP_StInfoSSAE_SetPos(this_00,*(float *)(((unsigned char *)this_00) + 0x48),*(float *)(((unsigned char *)this_00) + 0x4c) - param_1);
        lVar5 = *(long *)(((unsigned char *)self) + 0x48);
        bVar3 = uVar7 < (ulong)(*(long *)(((unsigned char *)self) + 0x50) - lVar5 >> 3);
        uVar6 = uVar7;
        uVar7 = (ulong)((int)uVar7 + 1);
      } while (bVar3);
    }
    lVar5 = *(long *)(((unsigned char *)self) + 0x60);
    if (*(long *)(((unsigned char *)self) + 0x68) != lVar5) {
      uVar6 = 1;
      uVar7 = 0;
      do {
        uVar8 = uVar6;
        this_02 = (FSprite *)(*(FSprite **)(lVar5 + uVar7 * 8));
        fVar9 = (float)FSprite_getPositionX(this_02);
        if ((ulong)(*(long *)(((unsigned char *)self) + 0x68) - *(long *)(((unsigned char *)self) + 0x60) >> 3) <= uVar7) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        fVar10 = (float)FSprite_getPositionY(*(FSprite **)(*(long *)(((unsigned char *)self) + 0x60) + uVar7 * 8));
        FSprite_setPosition(this_02,fVar9,param_1 + fVar10);
        lVar5 = *(long *)(((unsigned char *)self) + 0x60);
        uVar6 = (ulong)((int)uVar8 + 1);
        uVar7 = uVar8;
      } while (uVar8 < (ulong)(*(long *)(((unsigned char *)self) + 0x68) - lVar5 >> 3));
    }
    lVar5 = *(long *)(((unsigned char *)self) + 0x78);
    if (*(long *)(((unsigned char *)self) + 0x80) != lVar5) {
      uVar6 = 0;
      uVar7 = 1;
      do {
        this_01 = (FLabel *)(*(FLabel **)(lVar5 + uVar6 * 8));
        FLabel_setPosition(this_01,*(float *)(((unsigned char *)this_01) + 0x58),*(float *)(((unsigned char *)this_01) + 0x5c) - param_1)
        ;
        lVar5 = *(long *)(((unsigned char *)self) + 0x78);
        bVar3 = uVar7 < (ulong)(*(long *)(((unsigned char *)self) + 0x80) - lVar5 >> 3);
        uVar6 = uVar7;
        uVar7 = (ulong)((int)uVar7 + 1);
      } while (bVar3);
    }
  }
  return;
}


static lift_fn_register lift_reg_ScrollModule_moveFunc(0x3b4c54UL, (void *)static_cast<void (*)(ScrollModule *, float)>(&ScrollModule_moveFunc));
