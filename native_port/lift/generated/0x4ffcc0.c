#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AfxAppDeleteReq @ 0x4ffcc0

/* WARNING: Unknown calling convention -- yet parameter storage is locked */
/* AfxAppDeleteReq() */

void AfxAppDeleteReq(void)

{
  if ((*(int64_t *)&DAT_00d47bf8) != 0) {
    *(undefined1 *)(lift_load(&DAT_00d47bf8, 0, 8) + 8) = 1;
  }
  *(uint64_t *)&DAT_00d47bf8 = (uint64_t)(0);
  return;
}


static lift_fn_register lift_reg_AfxAppDeleteReq(0x3ffcc0UL, (void *)static_cast<void (*)()>(&AfxAppDeleteReq));
