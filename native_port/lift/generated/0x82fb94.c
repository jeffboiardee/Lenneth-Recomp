#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithTGAData @ 0x82fb94

/* cocos2d_Image_initWithTGAData(cocos2d::sImageTGA*) */

unsigned long __thiscall cocos2d_Image_initWithTGAData(Image *self,sImageTGA *param_1)

{
  uint uVar1;
  unsigned char sVar2;
  short sVar3;
  short sVar4;
  uint uVar5;
  long lVar6;
  long *plVar7;
  undefined8 uVar8;
  undefined4 uVar9;
  byte local_40 [16];
  void *local_30;
  long local_28;
  
  lVar6 = tpidr_el0;
  local_28 = *(long *)(lVar6 + 0x28);
  if (param_1 == (sImageTGA *)0x0) {
    uVar8 = 0;
    goto LAB_0082fca8;
  }
  sVar2 = ((unsigned char *)param_1)[4];
  if (sVar2 == (unsigned char)0xa) {
LAB_0082fbd4:
    sVar2 = ((unsigned char *)param_1)[5];
    if (sVar2 == (unsigned char)0x10) {
      uVar9 = 9;
    }
    else if (sVar2 == (unsigned char)0x20) {
      uVar9 = 2;
    }
    else {
      if (sVar2 != (unsigned char)0x18) goto LAB_0082fc14;
      uVar9 = 3;
    }
LAB_0082fc38:
    *(undefined4 *)(((unsigned char *)self) + 0x30) = uVar9;
  }
  else {
    if (sVar2 == (unsigned char)0x3) {
      if (((unsigned char *)param_1)[5] != (unsigned char)0x8) {
LAB_0082fc14:
        uVar8 = 0;
        if (*(void **)(((unsigned char *)param_1) + 0x10) != (void *)0x0) {
          free(*(void **)(((unsigned char *)param_1) + 0x10));
          uVar8 = 0;
          *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
        }
        goto LAB_0082fca8;
      }
      uVar9 = 6;
      goto LAB_0082fc38;
    }
    if (sVar2 == (unsigned char)0x2) goto LAB_0082fbd4;
  }
  sVar3 = *(short *)(((unsigned char *)param_1) + 6);
  *(int *)(((unsigned char *)self) + 0x20) = (int)sVar3;
  sVar4 = *(short *)(((unsigned char *)param_1) + 8);
  *(int *)(((unsigned char *)self) + 0x24) = (int)sVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = *(undefined8 *)(((unsigned char *)param_1) + 0x10);
  sVar2 = ((unsigned char *)param_1)[5];
  *(undefined4 *)(((unsigned char *)self) + 0x2c) = 8;
  uVar5 = (int)sVar4 * (int)sVar3 * (uint)(byte)sVar2;
  uVar1 = uVar5 + 7;
  if (-1 < (int)uVar5) {
    uVar1 = uVar5;
  }
  *(long *)(((unsigned char *)self) + 0x18) = (long)((ulong)uVar1 << 0x20) >> 0x23;
  plVar7 = (long *)cocos2d_FileUtils_getInstance();
  lift_icall((void *)(*plVar7 + 0xf8), local_40,plVar7,((unsigned char *)self) + 0x140);
  if ((local_40[0] & 1) != 0) {
    lift_delete(local_30);
  }
  uVar8 = 1;
LAB_0082fca8:
  if (*(long *)(lVar6 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar8;
}


static lift_fn_register lift_reg_cocos2d_Image_initWithTGAData(0x72fb94UL, (void *)static_cast<unsigned long (*)(Image *, sImageTGA *)>(&cocos2d_Image_initWithTGAData));
