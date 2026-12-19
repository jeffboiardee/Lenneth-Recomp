#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// reloadAllTextures @ 0x88a74c

/* lift_c_cocos2d_VolatileTextureMgr_reloadAllTextures() */

void cocos2d_VolatileTextureMgr_reloadAllTextures(void) LIFT_C_LABEL("cocos2d_VolatileTextureMgr_reloadAllTextures");
/* lift_c_cocos2d_VolatileTextureMgr_reloadAllTextures() */

void cocos2d_VolatileTextureMgr_reloadAllTextures(void)

{
  undefined *puVar1;
  undefined8 *puVar2;
  char cVar3;
  long lVar4;
  undefined *puVar5;
  undefined *puVar6;
  undefined *puVar7;
  bool bVar8;
  undefined4 uVar9;
  Image *self;
  long *plVar10;
  uchar *puVar11;
  long lVar12;
  ulong uVar13;
  char *pcVar14;
  undefined *puVar15;
  alignas(8) unsigned char aDStack_78[0x10];
  long local_68;
  
  puVar6 = (decltype(puVar6))lift_load(&PTR__isReloading_00bc2028, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR__textures_00bc0618, 0, 8);
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  puVar15 = (undefined *)(*(undefined **)((*(unsigned char **)&PTR__textures_00bc0618) + 8));
  bVar8 = puVar15 != (decltype(puVar15))lift_load(&PTR__textures_00bc0618, 0, 8);
  PTR__isReloading_00bc2028 = 1;
  if (bVar8) {
    do {
      cocos2d_Texture2D_releaseGLTexture((Texture2D *)**(undefined8 **)(puVar15 + 0x10));
      puVar7 = (decltype(puVar7))lift_load(&PTR_nothrow_00bc58f0, 0, 8);
      puVar15 = (undefined *)(*(undefined **)(puVar15 + 8));
    } while (puVar15 != puVar5);
    puVar15 = (undefined *)(*(undefined **)(puVar5 + 8));
    while (puVar15 != puVar5) {
      puVar1 = (undefined *)(*(undefined **)(puVar15 + 8));
      puVar2 = (undefined8 *)(*(undefined8 **)(puVar15 + 0x10));
      switch(*(undefined4 *)(puVar2 + 2)) {
      case 1:
        self = (Image *)(lift_new(0x158));
        if (self != (Image *)0x0) {
                    /* try { // try from 0088a824 to 0088a82b has its CatchHandler @ 0088a968 */
          cocos2d_Image_Image(self);
        }
        plVar10 = (long *)cocos2d_FileUtils_getInstance();
        lift_icall((void *)(*plVar10 + 0x20), (Data *)aDStack_78,plVar10,puVar2 + 6);
        if (self != (Image *)0x0) {
                    /* try { // try from 0088a848 to 0088a86b has its CatchHandler @ 0088a988 */
          puVar11 = (uchar *)cocos2d_Data_getBytes((Data *)aDStack_78);
          lVar12 = (decltype(lVar12))cocos2d_Data_getSize((Data *)aDStack_78);
          uVar13 = (decltype(uVar13))cocos2d_Image_initWithImageData(self,puVar11,lVar12);
          if ((uVar13 & 1) != 0) {
                    /* try { // try from 0088a870 to 0088a893 has its CatchHandler @ 0088a984 */
            uVar9 = (decltype(uVar9))cocos2d_Texture2D_getDefaultAlphaPixelFormat();
            cocos2d_Texture2D_setDefaultAlphaPixelFormat(*(undefined4 *)((long)puVar2 + 0x2c));
            cocos2d_Texture2D_initWithImage((Texture2D *)*puVar2,self);
            cocos2d_Texture2D_setDefaultAlphaPixelFormat(uVar9);
          }
                    /* try { // try from 0088a894 to 0088a89b has its CatchHandler @ 0088a988 */
          cocos2d_Ref_release((Ref *)self);
        }
        cocos2d_Data_dtor((Data *)aDStack_78);
      default:
        cVar3 = *(char *)(puVar2 + 9);
        break;
      case 2:
        cocos2d_Texture2D_initWithData(*puVar2,puVar2[3],(long)*(int *)(puVar2 + 4),*(undefined4 *)((long)puVar2 + 0x2c)
                   ,(int)*(float *)((long)puVar2 + 0x24),(int)*(float *)(puVar2 + 5));
        cVar3 = *(char *)(puVar2 + 9);
        break;
      case 3:
        if ((*(byte *)(puVar2 + 0xc) & 1) == 0) {
          pcVar14 = (char *)((long)puVar2 + 0x61);
        }
        else {
          pcVar14 = (char *)puVar2[0xe];
        }
        cocos2d_Texture2D_initWithString((Texture2D *)*puVar2,pcVar14,(FontDefinition *)(puVar2 + 0xf));
        cVar3 = *(char *)(puVar2 + 9);
        break;
      case 4:
        cocos2d_Texture2D_initWithImage((Texture2D *)*puVar2,(Image *)puVar2[1]);
        cVar3 = *(char *)(puVar2 + 9);
      }
      if (cVar3 != '\0') {
        cocos2d_Texture2D_generateMipmap((Texture2D *)*puVar2);
      }
      cocos2d_Texture2D_setTexParameters((Texture2D *)*puVar2,(_TexParams *)((long)puVar2 + 0x4c));
      puVar15 = (undefined *)(puVar1);
    }
  }
  *puVar6 = 0;
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_cocos2d_VolatileTextureMgr_reloadAllTextures_78a74c(0x78a74cUL, (void *)static_cast<void (*)()>(&cocos2d_VolatileTextureMgr_reloadAllTextures));
