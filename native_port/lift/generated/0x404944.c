#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// setCellRefTexture @ 0x404944

/* ss_CellCache_setCellRefTexture(ss::ProjectData const*, char const*, cocos2d::Texture2D*) */

undefined8 __thiscall
ss_CellCache_setCellRefTexture(CellCache *self,ProjectData *param_1,char *param_2,Texture2D *param_3)

{
  int iVar1;
  long lVar2;
  ulong uVar3;
  ProjectData *pPVar4;
  short sVar5;
  undefined8 uVar6;
  ulong uVar7;
  
  sVar5 = *(short *)(((unsigned char *)param_1) + 0x1c);
  if (sVar5 < 1) {
    uVar6 = 0;
  }
  else {
    uVar7 = 0;
    uVar6 = 0;
    pPVar4 = (ProjectData *)(((unsigned char *)param_1) + (long)*(int *)(((unsigned char *)param_1) + 0x10) + 4);
    do {
      iVar1 = strcmp(param_2,(char *)(((unsigned char *)param_1) + *(int *)(((unsigned char *)param_1) + *(int *)pPVar4)));
      if (iVar1 == 0) {
        lVar2 = *(long *)(((unsigned char *)self) + 0x30);
        uVar3 = *(long *)(((unsigned char *)self) + 0x38) - lVar2 >> 3;
        if (uVar3 <= uVar7) {
          __android_log_print(6,"cocos2d-x assert","%s function:%s line:%d",
                              "jni/../../../Classes/SS5Player/SS5Player.cpp","getReference",0xb0);
          lVar2 = *(long *)(((unsigned char *)self) + 0x30);
          uVar3 = *(long *)(((unsigned char *)self) + 0x38) - lVar2 >> 3;
        }
        if (uVar3 <= uVar7) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        uVar6 = 1;
        *(Texture2D **)(*(long *)(lVar2 + uVar7 * 8) + 8) = param_3;
        sVar5 = *(short *)(((unsigned char *)param_1) + 0x1c);
      }
      uVar7 = uVar7 + 1;
      pPVar4 = (ProjectData *)(((unsigned char *)pPVar4) + 0x2c);
    } while ((long)uVar7 < (long)sVar5);
  }
  return uVar6;
}


static lift_fn_register lift_reg_ss_CellCache_setCellRefTexture(0x304944UL, (void *)static_cast<undefined8 (*)(CellCache *, ProjectData *, char *, Texture2D *)>(&ss_CellCache_setCellRefTexture));
