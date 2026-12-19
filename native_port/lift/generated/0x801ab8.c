#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// pauseSchedulerAndActions @ 0x801ab8

/* cocos2d_Node_pauseSchedulerAndActions() */

void __thiscall cocos2d_Node_pauseSchedulerAndActions(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x00801ac0. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3c0), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_pauseSchedulerAndActions(0x701ab8UL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_pauseSchedulerAndActions));
