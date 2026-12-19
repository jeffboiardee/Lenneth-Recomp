#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// execute @ 0x86a130

/* cocos2d_CustomCommand_execute() */

void __thiscall cocos2d_CustomCommand_execute__0x86a130(CustomCommand *self)

{
  if (*(long **)(((unsigned char *)self) + 0x40) == (long *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x0086a140. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_icall((void *)(**(long **)(((unsigned char *)self) + 0x40) + 0x30), *(long **)(((unsigned char *)self) + 0x40));
  return;
}


static lift_fn_register lift_reg_cocos2d_CustomCommand_execute(0x76a130UL, (void *)static_cast<void (*)(CustomCommand *)>(&cocos2d_CustomCommand_execute__0x86a130));
