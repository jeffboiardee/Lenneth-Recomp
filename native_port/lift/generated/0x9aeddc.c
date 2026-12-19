#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jpeg_idct_1x1 @ 0x9aeddc

void jpeg_idct_1x1(long param_1,long param_2,short *param_3,long *param_4,uint param_5)

{
  *(undefined1 *)(*param_4 + (ulong)param_5) =
       *(undefined1 *)
        (*(long *)(param_1 + 0x1b8) +
         ((ulong)((int)*param_3 * **(int **)(param_2 + 0x58) + 0x1004U >> 3) & 0x3ff) + -0x180);
  return;
}


static lift_fn_register lift_reg_jpeg_idct_1x1(0x8aeddcUL, (void *)static_cast<void (*)(long, long, short *, long *, uint)>(&jpeg_idct_1x1));
