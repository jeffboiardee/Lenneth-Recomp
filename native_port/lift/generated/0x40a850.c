#include <type_traits>
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getNodeToParentTransform @ 0x40a850

/* ss_CustomSprite_getNodeToParentTransform() const */

CustomSprite * __thiscall ss_CustomSprite_getNodeToParentTransform(CustomSprite *self)

{
  long lVar1;
  alignas(16) unsigned char lift_frame_c0[0x80];
  undefined8 &local_c0 = *(undefined8 *)(lift_frame_c0 + 0x0);
  undefined8 &uStack_b8 = *(undefined8 *)(lift_frame_c0 + 0x8);
  undefined8 &local_b0 = *(undefined8 *)(lift_frame_c0 + 0x10);
  undefined8 &uStack_a8 = *(undefined8 *)(lift_frame_c0 + 0x18);
  undefined8 &uStack_a0 = *(undefined8 *)(lift_frame_c0 + 0x20);
  undefined8 &uStack_98 = *(undefined8 *)(lift_frame_c0 + 0x28);
  undefined8 &local_90 = *(undefined8 *)(lift_frame_c0 + 0x30);
  undefined8 &uStack_88 = *(undefined8 *)(lift_frame_c0 + 0x38);
  undefined8 &local_80 = *(undefined8 *)(lift_frame_c0 + 0x40);
  undefined8 &uStack_78 = *(undefined8 *)(lift_frame_c0 + 0x48);
  undefined8 &local_70 = *(undefined8 *)(lift_frame_c0 + 0x50);
  undefined8 &uStack_68 = *(undefined8 *)(lift_frame_c0 + 0x58);
  undefined8 &local_60 = *(undefined8 *)(lift_frame_c0 + 0x60);
  undefined8 &uStack_58 = *(undefined8 *)(lift_frame_c0 + 0x68);
  undefined8 &local_50 = *(undefined8 *)(lift_frame_c0 + 0x70);
  undefined8 &uStack_48 = *(undefined8 *)(lift_frame_c0 + 0x78);
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if (((unsigned char *)self)[0xf4] != (unsigned char)0x0) {
    cocos2d_Node_getNodeToParentTransform((Node *)self);
    if (*(long *)(((unsigned char *)self) + 0x5d8) != 0) {
      cocos2d_Mat4_Mat4((Mat4 *)&local_80,(Mat4 *)(*(long *)(((unsigned char *)self) + 0x5d8) + 0x500));
                    /* try { // try from 0040a898 to 0040a8a3 has its CatchHandler @ 0040a928 */
      cocos2d_Mat4_Mat4((Mat4 *)&local_c0,(Mat4 *)&local_80);
                    /* try { // try from 0040a8a8 to 0040a8b3 has its CatchHandler @ 0040a918 */
      cocos2d_Mat4_multiply((Mat4 *)&local_c0,(Mat4 *)(((unsigned char *)self) + 0xb4));
      uStack_68 = uStack_a8;
      local_70 = local_b0;
      uStack_58 = uStack_98;
      local_60 = uStack_a0;
      uStack_78 = uStack_b8;
      local_80 = local_c0;
      uStack_48 = uStack_88;
      local_50 = local_90;
      cocos2d_Mat4_dtor((Mat4 *)&local_c0);
      *(undefined8 *)(((unsigned char *)self) + 0xdc) = uStack_58;
      *(undefined8 *)(((unsigned char *)self) + 0xd4) = local_60;
      *(undefined8 *)(((unsigned char *)self) + 0xec) = uStack_48;
      *(undefined8 *)(((unsigned char *)self) + 0xe4) = local_50;
      *(undefined8 *)(((unsigned char *)self) + 0xbc) = uStack_78;
      *(undefined8 *)(((unsigned char *)self) + 0xb4) = local_80;
      *(undefined8 *)(((unsigned char *)self) + 0xcc) = uStack_68;
      *(undefined8 *)(((unsigned char *)self) + 0xc4) = local_70;
      cocos2d_Mat4_dtor((Mat4 *)&local_80);
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return (CustomSprite *)(((unsigned char *)self) + 0xb4);
}


static lift_fn_register lift_reg_ss_CustomSprite_getNodeToParentTransform(0x30a850UL, (void *)static_cast<CustomSprite * (*)(CustomSprite *)>(&ss_CustomSprite_getNodeToParentTransform));
