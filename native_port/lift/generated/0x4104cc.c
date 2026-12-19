#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Initialize @ 0x4104cc

/* ss_SsEffectRenderAtom_Initialize() */

void __thiscall ss_SsEffectRenderAtom_Initialize(SsEffectRenderAtom *self)

{
  undefined8 uVar1;
  
  uVar1 = (decltype(uVar1))NEON_fmov(0x3f800000,4);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x1;
  *(undefined4 *)(((unsigned char *)self) + 0x34) = 0x41200000;
  *(undefined4 *)(((unsigned char *)self) + 0x3c) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = uVar1;
  *(undefined2 *)(((unsigned char *)self) + 0x31) = 0;
  return;
}


static lift_fn_register lift_reg_ss_SsEffectRenderAtom_Initialize(0x3104ccUL, (void *)static_cast<void (*)(SsEffectRenderAtom *)>(&ss_SsEffectRenderAtom_Initialize));
