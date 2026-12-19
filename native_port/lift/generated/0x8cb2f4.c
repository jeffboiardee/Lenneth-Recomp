#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithString @ 0x8cb2f4

/* cocos2d_LabelAtlas_initWithString(lift_string const&, cocos2d::Texture2D*, int,
   int, int) */

bool __thiscall
cocos2d_LabelAtlas_initWithString(LabelAtlas *self,void *param_1,Texture2D *param_2,int param_3,int param_4,
          int param_5)

{
  bool bVar1;
  uint uVar2;
  ulong uVar3;
  
  uVar2 = (uint)((byte)*(byte *)param_1 >> 1);
  if (((byte)*(byte *)param_1 & 1) != 0) {
    uVar2 = *(uint *)((char *)param_1 + 8);
  }
  uVar3 = (decltype(uVar3))cocos2d_AtlasNode_initWithTexture((AtlasNode *)self,param_2,param_3,param_4,uVar2);
  bVar1 = (uVar3 & 1) != 0;
  if (bVar1) {
    *(int *)(((unsigned char *)self) + 0x3d8) = param_5;
    lift_icall((void *)(*(long *)((unsigned char *)self) + 0x540), self,param_1);
  }
  return bVar1;
}


static lift_fn_register lift_reg_cocos2d_LabelAtlas_initWithString(0x7cb2f4UL, (void *)static_cast<bool (*)(LabelAtlas *, void *, Texture2D *, int, int, int)>(&cocos2d_LabelAtlas_initWithString));
