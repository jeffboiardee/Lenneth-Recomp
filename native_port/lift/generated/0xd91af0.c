#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AAssetManager_fromJava @ 0xd91af0

/* WARNING: Control flow encountered bad instruction data */

void AAssetManager_fromJava(void)

{
                    /* WARNING: Bad instruction - Truncating control flow here */
  halt_baddata();
}


static lift_fn_register lift_reg_AAssetManager_fromJava(0xc91af0UL, (void *)static_cast<void (*)()>(&AAssetManager_fromJava));
