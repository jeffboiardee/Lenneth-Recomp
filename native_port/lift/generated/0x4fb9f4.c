#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCh @ 0x4fb9f4

/* MessageAccess_getCh() */

uint __thiscall MessageAccess_getCh(MessageAccess *self)

{
  uint uVar1;
  uint uVar2;
  MessageAccess *this_00;
  
  *(undefined8 *)(((unsigned char *)self) + 8) = *(undefined8 *)self;
  do {
    this_00 = (MessageAccess *)Utf8Helper_getUtf8Ch((char **)self);
    if ((long)(uintptr_t)this_00 == 0xd) {
      this_00 = (MessageAccess *)Utf8Helper_getUtf8Ch((char **)self);
    }
    uVar2 = (decltype(uVar2))MessageAccess_getCh_sub_getCtrl(this_00,(uint)this_00,(uchar **)self);
  } while ((uVar2 | 1) == 0x300d);
  uVar1 = 0x2e;
  if (uVar2 != 0x30fb) {
    uVar1 = uVar2;
  }
  return uVar1;
}


static lift_fn_register lift_reg_MessageAccess_getCh(0x3fb9f4UL, (void *)static_cast<uint (*)(MessageAccess *)>(&MessageAccess_getCh));
