#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jinit_marker_reader @ 0x3bce90

void thunk_0x3bce90__0x3bce90(void);
void thunk_0x3bce90__0x3bce90(void)

{
  lift_icall((void *)&PTR_jinit_marker_reader_00bb1fd8);
  return;
}


static lift_fn_register lift_reg_thunk_0x3bce90(0x2bce90UL, (void *)static_cast<void (*)()>(&thunk_0x3bce90__0x3bce90));
