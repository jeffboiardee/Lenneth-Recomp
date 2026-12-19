#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" long __cxa_begin_catch(...);
// FUN_003decd0 @ 0x3decd0

void FUN_003decd0(void) LIFT_C_LABEL("FUN_003decd0");
void FUN_003decd0(void)

{
  __cxa_begin_catch();
                    /* WARNING: Subroutine does not return */
  std::terminate();
}


static lift_fn_register lift_reg_FUN_003decd0(0x2decd0UL, (void *)static_cast<void (*)()>(&FUN_003decd0));
