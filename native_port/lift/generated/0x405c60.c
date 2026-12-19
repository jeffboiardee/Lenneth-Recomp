#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setSS5Manager @ 0x405c60

/* ss_Player_setSS5Manager() */

void __thiscall ss_Player_setSS5Manager(Player *self)

{
  undefined *puVar1;
  Ref *this_00;
  
  if ((Ref *)lift_load(&DAT_00c23548, 0, 8) == (Ref *)0x0) {
    this_00 = (Ref *)(lift_new(0x30));
                    /* try { // try from 00405c8c to 00405c8f has its CatchHandler @ 00405ce0 */
    cocos2d_Ref_Ref(this_00);
    puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2ea0, 0, 8);
    *(undefined8 *)(((unsigned char *)this_00) + 0x18) = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 0x20) = 0;
    *(undefined8 *)(((unsigned char *)this_00) + 0x10) = 0;
    *(undefined4 *)(((unsigned char *)this_00) + 0x28) = 0;
    *(undefined **)this_00 = puVar1 + 0x10;
    *(undefined2 *)(((unsigned char *)this_00) + 0x2c) = 1;
    cocos2d_Ref_autorelease(this_00);
    *(uint64_t *)&DAT_00c23548 = (uint64_t)this_00;
    cocos2d_Ref_retain(this_00);
  }
  *(Ref **)(((unsigned char *)self) + 0x538) = (Ref *)lift_load(&DAT_00c23548, 0, 8);
  return;
}


static lift_fn_register lift_reg_ss_Player_setSS5Manager(0x305c60UL, (void *)static_cast<void (*)(Player *)>(&ss_Player_setSS5Manager));
