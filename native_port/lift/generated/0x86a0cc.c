#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CustomCommand @ 0x86a0cc

/* cocos2d_CustomCommand_dtor() */

void __thiscall cocos2d_CustomCommand_dtor__0x86a0cc(CustomCommand *self)

{
  CustomCommand *pCVar1;
  code *pcVar2;
  
  pCVar1 = (CustomCommand *)(*(CustomCommand **)(((unsigned char *)self) + 0x40));
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc4550) + 0x10;
  if ((void *)(((unsigned char *)self) + 0x20) == (void *)pCVar1) {
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pCVar1) + 0x20));
  }
  else {
    if (pCVar1 == (CustomCommand *)0x0) goto LAB_0086a118;
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pCVar1) + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar2));
LAB_0086a118:
  cocos2d_RenderCommand_dtor((RenderCommand *)self);
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_cocos2d_CustomCommand_dtor__0x86a0cc(0x76a0ccUL, reinterpret_cast<void *>(&cocos2d_CustomCommand_dtor__0x86a0cc));
