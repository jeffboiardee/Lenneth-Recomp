#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// convertToWorldSpace @ 0x8026d0

/* cocos2d_Node_convertToWorldSpace(cocos2d::Vec2 const&) const */

void __thiscall cocos2d_Node_convertToWorldSpace(Node *self,Vec2 *param_1)

{
  long lVar1;
  undefined8 *in_x8;
  undefined8 local_98 [2];
  float local_88;
  float fStack_84;
  float local_80;
  alignas(8) unsigned char aMStack_78[0x40];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x420), (Mat4 *)aMStack_78);
                    /* try { // try from 0080270c to 00802717 has its CatchHandler @ 008027a0 */
  cocos2d_Vec3_Vec3((Vec3 *)&local_88,*(float *)param_1,*(float *)(((unsigned char *)param_1) + 4),0.0);
                    /* try { // try from 00802718 to 0080271f has its CatchHandler @ 00802790 */
  cocos2d_Vec3_Vec3((Vec3 *)local_98);
                    /* try { // try from 00802728 to 00802737 has its CatchHandler @ 00802780 */
  cocos2d_Mat4_transformVector((Mat4 *)aMStack_78,local_88,fStack_84,local_80,1.0,(Vec3 *)local_98);
  *in_x8 = (undefined8)(local_98[0]);
  cocos2d_Vec3_dtor((Vec3 *)local_98);
  cocos2d_Vec3_dtor((Vec3 *)&local_88);
  cocos2d_Mat4_dtor((Mat4 *)aMStack_78);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_convertToWorldSpace(0x7026d0UL, (void *)static_cast<void (*)(Node *, Vec2 *)>(&cocos2d_Node_convertToWorldSpace));
