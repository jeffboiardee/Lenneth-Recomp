#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addComponent @ 0x8029d0

/* cocos2d_Node_addComponent(cocos2d::Component*) */

uint __thiscall cocos2d_Node_addComponent(Node *self,Component *param_1)

{
  long lVar1;
  uint uVar2;
  ComponentContainer *this_00;
  code *pcVar3;
    alignas(8) unsigned char frame_70[0x28];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  if (*(long *)(((unsigned char *)self) + 0x1e8) == 0) {
    this_00 = (ComponentContainer *)(lift_new(0x30));
    if (this_00 != (ComponentContainer *)0x0) {
                    /* try { // try from 00802a18 to 00802a23 has its CatchHandler @ 00802ac0 */
      cocos2d_ComponentContainer_ComponentContainer(this_00,self);
    }
    *(ComponentContainer **)(((unsigned char *)self) + 0x1e8) = this_00;
  }
  (*((undefined **)((char *)frame_70 + 0x0))) = (*(unsigned char **)&PTR_vtable_00bc0218) + 0x10;
  (*((Node **)((char *)frame_70 + 0x8))) = self;
  (*((long **)((char *)frame_70 + 0x20))) = (long *)((undefined **)((char *)frame_70 + 0x0));
                    /* try { // try from 00802a50 to 00802a5f has its CatchHandler @ 00802adc */
  cocos2d_Scheduler_schedulePerFrame(*(Scheduler **)(((unsigned char *)self) + 0x1c8),(function *)((undefined **)((char *)frame_70 + 0x0)),self,0,((unsigned char *)self)[0x1e0] == (unsigned char)0x0);
  if (((undefined **)((char *)frame_70 + 0x0)) == (undefined **)(*((long **)((char *)frame_70 + 0x20)))) {
    pcVar3 = (code *)(*(void **)(*((unsigned char *)(*((long **)((char *)frame_70 + 0x20)))) + 0x20));
  }
  else {
    if ((*((long **)((char *)frame_70 + 0x20))) == (long *)0x0) goto LAB_00802a88;
    pcVar3 = (code *)(*(void **)(*((unsigned char *)(*((long **)((char *)frame_70 + 0x20)))) + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar3));
LAB_00802a88:
  uVar2 = (decltype(uVar2))cocos2d_ComponentContainer_add(*(ComponentContainer **)(((unsigned char *)self) + 0x1e8),param_1);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar2 & 1;
}


static lift_fn_register lift_reg_cocos2d_Node_addComponent(0x7029d0UL, (void *)static_cast<uint (*)(Node *, Component *)>(&cocos2d_Node_addComponent));
