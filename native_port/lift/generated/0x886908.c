#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithTexture @ 0x886908

/* cocos2d_TextureAtlas_initWithTexture(cocos2d::Texture2D*, long) */

unsigned long __thiscall
cocos2d_TextureAtlas_initWithTexture(TextureAtlas *self,Texture2D *param_1,long param_2)

{
  ushort uVar1;
  ushort uVar2;
  long lVar3;
  void *__s;
  void *__s_00;
  undefined8 uVar4;
  long lVar5;
  ulong uVar6;
  int iVar7;
  code *pcVar8;
  uint uVar9;
    alignas(8) unsigned char frame_a8[0x18];
    alignas(8) unsigned char frame_90[0x28];
  undefined **local_70;
  long local_58;
  
  lVar3 = tpidr_el0;
  local_58 = *(long *)(lVar3 + 0x28);
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(long *)(((unsigned char *)self) + 0x30) = param_2;
  *(Texture2D **)(((unsigned char *)self) + 0x38) = param_1;
  if (param_1 != (Texture2D *)0x0) {
    cocos2d_Ref_retain((Ref *)param_1);
    param_2 = *(long *)(((unsigned char *)self) + 0x30);
  }
  __s = malloc(param_2 * 0x60);
  *(void **)(((unsigned char *)self) + 0x40) = __s;
  __s_00 = malloc(param_2 * 0xc);
  *(void **)(((unsigned char *)self) + 0x10) = __s_00;
  if ((0 < param_2) && (__s == (void *)0x0 || __s_00 == (void *)0x0)) {
    if (__s != (void *)0x0) {
      free(__s);
      __s_00 = *(void **)(((unsigned char *)self) + 0x10);
      *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
    }
    if (__s_00 != (void *)0x0) {
      free(__s_00);
      *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
    }
    uVar4 = 0;
    if (*(Ref **)(((unsigned char *)self) + 0x38) != (Ref *)0x0) {
      cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x38));
      uVar4 = 0;
      *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
    }
    goto LAB_00886b40;
  }
  memset(__s,0,param_2 * 0x60);
  memset(__s_00,0,param_2 * 0xc);
  lift_string_lift_string(((lift_string *)frame_a8),"event_renderer_recreated");
  (*((undefined **)((char *)frame_90 + 0x0))) = (*(unsigned char **)&PTR_vtable_00bc4810) + 0x10;
  (*((undefined8 *)((char *)frame_90 + 0x10))) = 0;
  (*((undefined **)((char *)frame_90 + 0x8))) = (undefined *)lift_load(&PTR_listenRendererRecreated_00bc1770, 0, 8);
                    /* try { // try from 00886a34 to 00886a3f has its CatchHandler @ 00886b70 */
  (*((TextureAtlas **)((char *)frame_90 + 0x18))) = self;
  local_70 = ((undefined **)((char *)frame_90 + 0x0));
  uVar4 = (undefined8)cocos2d_EventListenerCustom_create((void *)((lift_string *)frame_a8),(function *)((undefined **)((char *)frame_90 + 0x0)));
  *(undefined8 *)(((unsigned char *)self) + 0x48) = uVar4;
  if (((undefined **)((char *)frame_90 + 0x0)) == local_70) {
    pcVar8 = (code *)(*(void **)(*local_70 + 0x20));
LAB_00886a68:
    lift_fcall((unsigned long)((unsigned long)pcVar8));
  }
  else if (local_70 != (undefined **)0x0) {
    pcVar8 = (code *)(*(void **)(*local_70 + 0x28));
    goto LAB_00886a68;
  }
  if (((byte)((unsigned char *)frame_a8)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_a8 + 0x10))));
  }
  lVar5 = (decltype(lVar5))cocos2d_Director_getInstance();
  cocos2d_EventDispatcher_addEventListenerWithFixedPriority(*(EventDispatcher **)(lVar5 + 0xb0),*(EventListener **)(((unsigned char *)self) + 0x48),-1);
  if (0 < *(long *)(((unsigned char *)self) + 0x30)) {
    lVar5 = 0;
    uVar9 = 5;
    do {
      iVar7 = (int)lVar5;
      *(short *)(*(long *)(((unsigned char *)self) + 0x10) + (ulong)(uVar9 - 5) * 2) = (short)(iVar7 << 2);
      uVar1 = (ushort)(iVar7 << 2) | 1;
      *(ushort *)(*(long *)(((unsigned char *)self) + 0x10) + (ulong)(uVar9 - 4) * 2) = uVar1;
      uVar2 = (ushort)(iVar7 << 2) | 2;
      *(ushort *)(*(long *)(((unsigned char *)self) + 0x10) + (ulong)(uVar9 - 3) * 2) = uVar2;
      lVar5 = lVar5 + 1;
      *(ushort *)(*(long *)(((unsigned char *)self) + 0x10) + (ulong)(uVar9 - 2) * 2) = (ushort)(iVar7 << 2) | 3;
      *(ushort *)(*(long *)(((unsigned char *)self) + 0x10) + (ulong)(uVar9 - 1) * 2) = uVar2;
      *(ushort *)(*(long *)(((unsigned char *)self) + 0x10) + (ulong)uVar9 * 2) = uVar1;
      uVar9 = uVar9 + 6;
    } while (lVar5 < *(long *)(((unsigned char *)self) + 0x30));
  }
  cocos2d_Configuration_getInstance();
  uVar6 = (decltype(uVar6))cocos2d_Configuration_supportsShareableVAO();
  if ((uVar6 & 1) == 0) {
    cocos2d_TextureAtlas_setupVBO(self);
  }
  else {
    cocos2d_TextureAtlas_setupVBOandVAO(self);
  }
  uVar4 = 1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x24) = 0x1;
LAB_00886b40:
  if (*(long *)(lVar3 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar4;
}


static lift_fn_register lift_reg_cocos2d_TextureAtlas_initWithTexture(0x786908UL, (void *)static_cast<unsigned long (*)(TextureAtlas *, Texture2D *, long)>(&cocos2d_TextureAtlas_initWithTexture));
