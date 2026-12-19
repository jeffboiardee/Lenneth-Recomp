#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addStringTexture @ 0x88a3bc

/* cocos2d_VolatileTextureMgr_addStringTexture(cocos2d::Texture2D*, char const*,
   cocos2d::FontDefinition const&) */

void cocos2d_VolatileTextureMgr_addStringTexture(Texture2D *param_1,char *param_2,FontDefinition *param_3)

{
  ulong uVar1;
  FontDefinition *pFVar2;
  long lVar3;
  size_t sVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  
  if (LIFT_DATA_PTR_BYTE(0xac2028) == '\0') {
    lVar3 = (decltype(lVar3))cocos2d_VolatileTextureMgr_findVolotileTexture(param_1);
    *(undefined4 *)(lVar3 + 0x10) = 3;
    sVar4 = strlen(param_2);
    lift_string_assign((lift_string *)
           (lVar3 + 0x60),param_2,sVar4);
    if ((lift_string *)
        (lVar3 + 0x78) !=
        (lift_string *)param_3) {
      uVar1 = *(ulong *)(((unsigned char *)param_3) + 8);
      pFVar2 = (FontDefinition *)(*(FontDefinition **)(((unsigned char *)param_3) + 0x10));
      if (((byte)*(byte *)param_3 & 1) == 0) {
        pFVar2 = (FontDefinition *)(((unsigned char *)param_3) + 1);
        uVar1 = (ulong)((byte)*(byte *)param_3 >> 1);
      }
      lift_string_assign((lift_string *)
             (lVar3 + 0x78),(char *)pFVar2,uVar1);
    }
    uVar5 = *(undefined8 *)(((unsigned char *)param_3) + 0x18);
    *(undefined4 *)(lVar3 + 0x98) = *(undefined4 *)(((unsigned char *)param_3) + 0x20);
    *(undefined8 *)(lVar3 + 0x90) = uVar5;
    lift_assign_blob((Size *)(lVar3 + 0x9c),(Size *)(((unsigned char *)param_3) + 0x24));
    *(undefined4 *)(lVar3 + 0xa4) = *(undefined4 *)(((unsigned char *)param_3) + 0x2c);
    *(unsigned char *)(lVar3 + 0xa8) = ((unsigned char *)param_3)[0x30];
    lift_assign_blob((Size *)(lVar3 + 0xac),(Size *)(((unsigned char *)param_3) + 0x34));
    *(undefined8 *)(lVar3 + 0xb4) = *(undefined8 *)(((unsigned char *)param_3) + 0x3c);
    uVar6 = *(undefined8 *)(((unsigned char *)param_3) + 0x4c);
    uVar5 = *(undefined8 *)(((unsigned char *)param_3) + 0x44);
    *(undefined4 *)(lVar3 + 0xcc) = *(undefined4 *)(((unsigned char *)param_3) + 0x54);
    *(undefined8 *)(lVar3 + 0xc4) = uVar6;
    *(undefined8 *)(lVar3 + 0xbc) = uVar5;
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_VolatileTextureMgr_addStringTexture(0x78a3bcUL, (void *)static_cast<void (*)(Texture2D *, char *, FontDefinition *)>(&cocos2d_VolatileTextureMgr_addStringTexture));
