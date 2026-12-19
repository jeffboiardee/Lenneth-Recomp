#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
// getTexture @ 0x404b50

/* ss_CellCache_getTexture(ss::ProjectData const*, char const*) */

undefined8 __thiscall ss_CellCache_getTexture(CellCache *self,ProjectData *param_1,char *param_2)

{
  short sVar1;
  int iVar2;
  Director *this_00;
  TextureCache *this_01;
  undefined8 uVar3;
  long lVar4;
  ulong uVar5;
  ProjectData *pPVar6;
  
  sVar1 = *(short *)(((unsigned char *)param_1) + 0x1c);
  if (0 < (long)sVar1) {
    uVar5 = 0;
    pPVar6 = (ProjectData *)(((unsigned char *)param_1) + (long)*(int *)(((unsigned char *)param_1) + 0x10) + 4);
    do {
      iVar2 = strcmp(param_2,(char *)(((unsigned char *)param_1) + *(int *)(((unsigned char *)param_1) + *(int *)pPVar6)));
      if (iVar2 == 0) {
        if ((ulong)(*(long *)(((unsigned char *)self) + 0x38) - *(long *)(((unsigned char *)self) + 0x30) >> 3) <= uVar5) {
                    /* WARNING: Subroutine does not return */
          FUN_003ea158("vector");
        }
        lVar4 = *(long *)(*(long *)(((unsigned char *)self) + 0x30) + uVar5 * 8);
        this_00 = (Director *)cocos2d_Director_getInstance();
        this_01 = (TextureCache *)cocos2d_Director_getTextureCache(this_00);
        uVar3 = (decltype(uVar3))cocos2d_TextureCache_getTextureForKey(this_01,(void *)(lVar4 + 0x20));
        return uVar3;
      }
      uVar5 = uVar5 + 1;
      pPVar6 = (ProjectData *)(((unsigned char *)pPVar6) + 0x2c);
    } while ((long)uVar5 < (long)sVar1);
  }
  return 0;
}


static lift_fn_register lift_reg_ss_CellCache_getTexture(0x304b50UL, (void *)static_cast<undefined8 (*)(CellCache *, ProjectData *, char *)>(&ss_CellCache_getTexture));
