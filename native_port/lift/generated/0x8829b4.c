#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithImage @ 0x8829b4

/* cocos2d_Texture2D_initWithImage(cocos2d::Image*, cocos2d::Texture2D::PixelFormat) */

unsigned long __thiscall cocos2d_Texture2D_initWithImage__0x8829b4(Texture2D *self,Image *param_1,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  long lVar4;
  void *__ptr;
  int iVar5;
  undefined4 uVar6;
  Configuration *this_00;
  undefined8 uVar7;
  ulong uVar8;
  Image *pIVar9;
  int iVar10;
  Texture2D *pTVar11;
  void *pvVar12;
  undefined8 local_98;
  void *pvStack_90;
  alignas(8) unsigned char aSStack_88[0x8];
    alignas(8) unsigned char frame_80[0x18];
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  if (param_1 == (Image *)0x0) {
    uVar7 = 0;
    goto LAB_00882aec;
  }
  iVar1 = *(int *)(((unsigned char *)param_1) + 0x20);
  iVar2 = *(int *)(((unsigned char *)param_1) + 0x24);
  lift_string_basic_string((lift_string *)
               ((void **)((char *)frame_80 + 0x0)),(void *)(((unsigned char *)param_1) + 0x140));
  pTVar11 = (Texture2D *)(((unsigned char *)self) + 0x50);
  if ((*(unsigned char *)pTVar11 & 1) == 0) {
    *(undefined2 *)pTVar11 = 0;
  }
  else {
    **(undefined1 **)(((unsigned char *)self) + 0x60) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
    if ((((unsigned char *)self)[0x50] & 1) != 0) {
      lift_delete(*(void **)(((unsigned char *)self) + 0x60));
      *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
    }
  }
  *(undefined8 *)(((unsigned char *)self) + 0x60) = (*((undefined8 *)((char *)frame_80 + 0x10)));
  *(ulong *)(((unsigned char *)self) + 0x58) = CONCAT44((*((undefined4 *)((char *)frame_80 + 0xc))),(*((undefined4 *)((char *)frame_80 + 0x8))));
  *(void **)pTVar11 = (*((void **)((char *)frame_80 + 0x0)));
  this_00 = (Configuration *)cocos2d_Configuration_getInstance();
  iVar5 = cocos2d_Configuration_getMaxTextureSize(this_00);
  uVar7 = 0;
  if ((iVar5 < iVar1) || (iVar5 < iVar2)) goto LAB_00882aec;
  pvVar12 = *(void **)(((unsigned char *)param_1) + 0x10);
  cocos2d_Size_Size((Size *)aSStack_88,(float)iVar1,(float)iVar2);
  iVar3 = *(int *)(((unsigned char *)param_1) + 0x30);
  iVar10 = *(int *)(((unsigned char *)param_1) + 0x138);
  iVar5 = iVar3;
  if (1 < param_3 + 1U) {
    iVar5 = param_3;
  }
  if (iVar10 < 2) {
    uVar7 = *(undefined8 *)(((unsigned char *)param_1) + 0x18);
    uVar8 = (decltype(uVar8))cocos2d_Image_isCompressed(param_1);
    if ((uVar8 & 1) != 0) {
      iVar3 = *(int *)(((unsigned char *)param_1) + 0x30);
      (*((undefined4 *)((char *)frame_80 + 0x8))) = (undefined4)uVar7;
      pIVar9 = (Image *)((void **)((char *)frame_80 + 0x0));
      iVar10 = 1;
      (*((void **)((char *)frame_80 + 0x0))) = pvVar12;
      goto LAB_00882ad4;
    }
    local_98 = 0;
    pvStack_90 = (void *)0x0;
    uVar6 = (decltype(uVar6))cocos2d_Texture2D_convertDataToFormat(pvVar12,uVar7,iVar3,iVar5,&pvStack_90,&local_98);
    __ptr = pvStack_90;
    (*((void **)((char *)frame_80 + 0x0))) = pvStack_90;
    (*((undefined4 *)((char *)frame_80 + 0x8))) = (undefined4)local_98;
    cocos2d_Texture2D_initWithMipmaps(self,((void **)((char *)frame_80 + 0x0)),1,uVar6,iVar1,iVar2);
    if ((__ptr != (void *)0x0) && (__ptr != pvVar12)) {
      free(__ptr);
    }
  }
  else {
    pIVar9 = (Image *)(((unsigned char *)param_1) + 0x38);
LAB_00882ad4:
    cocos2d_Texture2D_initWithMipmaps(self,pIVar9,iVar10,iVar3,iVar1,iVar2);
  }
  uVar7 = 1;
  ((unsigned char *)self)[0x2c] = *(unsigned char *)(((unsigned char *)param_1) + 0x13c);
LAB_00882aec:
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar7;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_initWithImage(0x7829b4UL, (void *)static_cast<unsigned long (*)(Texture2D *, Image *, int)>(&cocos2d_Texture2D_initWithImage__0x8829b4));
