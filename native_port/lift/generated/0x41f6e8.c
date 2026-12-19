#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~DownloadScene @ 0x41f6e8

/* DownloadScene_dtor() */

void __thiscall DownloadScene_dtor(DownloadScene *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc1b48) + 0x10;
  if ((((unsigned char *)self)[0x18] & 1) != 0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x28));
  }
  lift_delete(self);
  return;
}


static lift_fn_register lift_reg_DownloadScene_dtor(0x31f6e8UL, (void *)static_cast<void (*)(DownloadScene *)>(&DownloadScene_dtor));
