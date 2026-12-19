#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// VolatileTexture @ 0x88a084

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* cocos2d_VolatileTexture_VolatileTexture(cocos2d::Texture2D*) */

void __thiscall cocos2d_VolatileTexture_VolatileTexture(VolatileTexture *self,Texture2D *param_1)

{
  alignas(8) unsigned char VVar1[0xd0];
  undefined2 uVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  
  *(Texture2D **)self = param_1;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x24));
  *(undefined4 *)(((unsigned char *)self) + 0x2c) = 2;
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 0x30),"");
  *(unsigned char *)((char *)((unsigned char *)self) + 0x48) = 0x0;
                    /* try { // try from 0088a0d8 to 0088a0e3 has its CatchHandler @ 0088a18c */
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 0x60),"");
  uVar3 = (decltype(uVar3))lift_load(&DAT_009c93c8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x94) = uVar3;
                    /* try { // try from 0088a104 to 0088a137 has its CatchHandler @ 0088a19c */
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0x9c),(Size *)lift_load(&PTR_ZERO_00bc2620, 0, 8));
  lift_store(&VVar1, (uint64_t)(*(unsigned char *)((*(unsigned char **)&PTR_WHITE_00bc3bb8) + 2)));
  uVar2 = *(undefined2 *)lift_load(&PTR_WHITE_00bc3bb8, 0, 8);
  *(undefined2 *)(((unsigned char *)self) + 0xa7) = 0xff;
  ((unsigned char *)self)[0xa6] = VVar1[0];
  *(undefined2 *)(((unsigned char *)self) + 0xa4) = uVar2;
  cocos2d_Size_Size((Size *)(((unsigned char *)self) + 0xac));
  *(unsigned char *)((char *)((unsigned char *)self) + 0xbc) = 0x0;
  *(undefined8 *)(((unsigned char *)self) + 0xb4) = 0;
  uVar2 = *(undefined2 *)lift_load(&PTR_BLACK_00bc3150, 0, 8);
  lift_store(&VVar1, (uint64_t)(*(unsigned char *)((*(unsigned char **)&PTR_BLACK_00bc3150) + 2)));
  ((unsigned char *)self)[200] = (unsigned char)0x1;
  uVar4 = (decltype(uVar4))lift_load(&_UNK_009ca838, 0, 8);
  uVar3 = (decltype(uVar3))lift_load(&_DAT_009ca830, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0xc0) = 0xff;
  *(undefined4 *)(((unsigned char *)self) + 0xc4) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0xcc) = 0;
  ((unsigned char *)self)[0xbf] = VVar1[0];
  *(undefined2 *)(((unsigned char *)self) + 0xbd) = uVar2;
  *(undefined8 *)(((unsigned char *)self) + 0x54) = uVar4;
  *(undefined8 *)(((unsigned char *)self) + 0x4c) = uVar3;
  return;
}


static lift_fn_register lift_reg_cocos2d_VolatileTexture_VolatileTexture(0x78a084UL, (void *)static_cast<void (*)(VolatileTexture *, Texture2D *)>(&cocos2d_VolatileTexture_VolatileTexture));
