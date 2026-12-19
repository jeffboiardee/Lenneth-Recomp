#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setResourceManager @ 0x405bac

/* ss_Player_setResourceManager(ResourceManager*) */

void __thiscall ss_Player_setResourceManager(Player *self,ResourceManager *param_1)

{
  undefined *puVar1;
  Ref *this_00;
  
  if (*(Ref **)(((unsigned char *)self) + 0x4d8) != (Ref *)0x0) {
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x4d8));
    *(undefined8 *)(((unsigned char *)self) + 0x4d8) = 0;
  }
  if ((param_1 == (ResourceManager *)0x0) &&
     (param_1 = (ResourceManager *)lift_load(&DAT_00c23540, 0, 8), (Ref *)lift_load(&DAT_00c23540, 0, 8) == (Ref *)0x0)) {
    this_00 = (Ref *)(lift_new(0x28));
                    /* try { // try from 00405bf0 to 00405bf3 has its CatchHandler @ 00405c4c */
    cocos2d_Ref_Ref(this_00);
    puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc1bd0, 0, 8);
    *(undefined8 *)(((unsigned char *)this_00) + 0x20) = 0;
    *(undefined **)this_00 = puVar1 + 0x10;
    *(undefined8 *)(((unsigned char *)this_00) + 0x18) = 0;
    *(Ref **)(((unsigned char *)this_00) + 0x10) = (Ref *)(((unsigned char *)this_00) + 0x18);
    cocos2d_Ref_autorelease(this_00);
    *(uint64_t *)&DAT_00c23540 = (uint64_t)this_00;
    cocos2d_Ref_retain(this_00);
    param_1 = (ResourceManager *)lift_load(&DAT_00c23540, 0, 8);
    if ((Ref *)lift_load(&DAT_00c23540, 0, 8) == (Ref *)0x0) goto LAB_00405c38;
  }
  cocos2d_Ref_retain((Ref *)param_1);
LAB_00405c38:
  *(ResourceManager **)(((unsigned char *)self) + 0x4d8) = param_1;
  return;
}


static lift_fn_register lift_reg_ss_Player_setResourceManager(0x305bacUL, (void *)static_cast<void (*)(Player *, ResourceManager *)>(&ss_Player_setResourceManager));
