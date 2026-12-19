#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x4ae140

/* WindowManager_PARTS_DATA_init(char const*, int, cocos2d::Node*) */

void __thiscall
WindowManager_PARTS_DATA_init(PARTS_DATA *self,char *param_1,int param_2,Node *param_3)

{
  long lVar1;
  undefined8 uVar2;
    alignas(8) unsigned char frame_50[0x18];
  long local_38;
  
  lVar1 = tpidr_el0;
  local_38 = *(long *)(lVar1 + 0x28);
  lift_string_lift_string(((lift_string *)frame_50),param_1);
                    /* try { // try from 004ae174 to 004ae17f has its CatchHandler @ 004ae1e8 */
  uVar2 = (decltype(uVar2))cocos2d_Sprite_create((void *)((lift_string *)frame_50));
  *(undefined8 *)self = uVar2;
  if (((byte)((unsigned char *)frame_50)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_50 + 0x10))));
    uVar2 = *(undefined8 *)self;
  }
  lift_icall((void *)(*(long *)((unsigned char *)param_3) + 0x200), param_3,uVar2,param_2);
  lift_icall((void *)(**(long **)((unsigned char *)self) + 0x160), *(long **)self,0);
  if (*(long *)(lVar1 + 0x28) != local_38) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_WindowManager_PARTS_DATA_init(0x3ae140UL, (void *)static_cast<void (*)(PARTS_DATA *, char *, int, Node *)>(&WindowManager_PARTS_DATA_init));
