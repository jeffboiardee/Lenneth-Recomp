#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x6e8584

/* Title_movie_title_initvars_init() */

extern "C" void Title_movie_title_initvars_init(void)

{
  *(undefined8 *)lift_load(&PTR_TitlemovieBuff_00bc5b48, 0, 8) = 0;
  return;
}


static lift_fn_register lift_reg_Title_movie_title_initvars_init(0x5e8584UL, (void *)static_cast<void (*)()>(&Title_movie_title_initvars_init));
