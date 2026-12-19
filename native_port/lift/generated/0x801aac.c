#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// resumeSchedulerAndActions @ 0x801aac

/* cocos2d_Node_resumeSchedulerAndActions() */

void __thiscall cocos2d_Node_resumeSchedulerAndActions(Node *self)

{
                    /* WARNING: Could not recover jumptable at 0x00801ab4. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x3b8), self);
  return;
}


static lift_fn_register lift_reg_cocos2d_Node_resumeSchedulerAndActions(0x701aacUL, (void *)static_cast<void (*)(Node *)>(&cocos2d_Node_resumeSchedulerAndActions));
