#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long __cxa_begin_catch(...);
// __cxa_begin_catch @ 0xd91718

/* WARNING: Control flow encountered bad instruction data */

void __cxa_begin_catch(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


static lift_fn_register lift_reg___cxa_begin_catch(0xc91718UL, (void *)static_cast<void (*)()>(&__cxa_begin_catch));
