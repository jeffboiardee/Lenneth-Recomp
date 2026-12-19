#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~CustomCommand @ 0x86a070

/* cocos2d_CustomCommand_dtor() */

void __thiscall cocos2d_CustomCommand_dtor(CustomCommand *self)

{
  CustomCommand *pCVar1;
  code *pcVar2;
  
  pCVar1 = (CustomCommand *)(*(CustomCommand **)(((unsigned char *)self) + 0x40));
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc4550) + 0x10;
  if ((void *)(((unsigned char *)self) + 0x20) == (void *)pCVar1) {
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pCVar1) + 0x20));
  }
  else {
    if (pCVar1 == (CustomCommand *)0x0) goto LAB_0086a0bc;
    pcVar2 = (code *)(*(void **)(*(long *)((unsigned char *)pCVar1) + 0x28));
  }
  // NOTE: hand-fixed: std::function functor destroy()/destroy_deallocate() takes the functor as this (x0 = pCVar1).
  ((void (*)(void *))lift_resolve((unsigned long)pcVar2))(pCVar1);
LAB_0086a0bc:
  cocos2d_RenderCommand_dtor((RenderCommand *)self);
  return;
}

static lift_fn_register lift_reg_cocos2d_CustomCommand_dtor_76a070(0x76a070UL, (void *)static_cast<void (*)(CustomCommand *)>(&cocos2d_CustomCommand_dtor));
