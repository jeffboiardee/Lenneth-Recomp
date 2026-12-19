#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// __vsprintf_chk @ 0xd91550

/* WARNING: Control flow encountered bad instruction data */

void __vsprintf_chk(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


static lift_fn_register lift_reg___vsprintf_chk(0xc91550UL, (void *)static_cast<void (*)()>(&__vsprintf_chk));
