#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// jcopy_sample_rows @ 0x98fcf8

void jcopy_sample_rows(long param_1,int param_2,long param_3,int param_4,int param_5,uint param_6)

{
  long lVar1;
  long lVar2;
  long lVar3;
  
  if (0 < param_5) {
    lVar3 = 0;
    do {
      lVar1 = lVar3 * 8;
      lVar2 = lVar3 * 8;
      lVar3 = lVar3 + 1;
      memcpy(*(void **)(param_3 + (long)param_4 * 8 + lVar1),
             *(void **)(param_1 + (long)param_2 * 8 + lVar2),(ulong)param_6);
    } while (lVar3 != (ulong)(param_5 - 1) + 1);
  }
  return;
}


static lift_fn_register lift_reg_jcopy_sample_rows(0x88fcf8UL, (void *)static_cast<void (*)(long, int, long, int, int, uint)>(&jcopy_sample_rows));
