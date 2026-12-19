#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void cocos2d_Ref_Ref(Ref *self);
// Scheduler @ 0x84fed8

/* cocos2d_Scheduler_Scheduler() */

void __thiscall cocos2d_Scheduler_Scheduler(Scheduler *self)

{
  undefined *puVar1;
  
  cocos2d_Ref_Ref((Ref *)self);
  *(undefined4 *)(((unsigned char *)self) + 0xc) = 0x3f800000;
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc0708, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined2 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
                    /* try { // try from 0084ff30 to 0084ff3b has its CatchHandler @ 0084ff50 */
  ((std::vector<std::function<void()>> *)((((unsigned char *)self) + 0x48)))->reserve(0x1e);
  return;
}


static lift_fn_register lift_reg_cocos2d_Scheduler_Scheduler(0x74fed8UL, (void *)static_cast<void (*)(Scheduler *)>(&cocos2d_Scheduler_Scheduler));
