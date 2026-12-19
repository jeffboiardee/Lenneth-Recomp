#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_crc_finish @ 0x968d28

unsigned long lift_c_png_crc_finish(long param_1,uint param_2) LIFT_C_LABEL("png_crc_finish");
unsigned long lift_c_png_crc_finish(long param_1,uint param_2)

{
  uint uVar1;
  undefined8 uVar2;
  undefined1 auStack_408 [1024];
  long local_8;
  
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  do {
    if (param_2 == 0) {
LAB_00968d94:
      uVar2 = (decltype(uVar2))png_crc_error(param_1);
      if ((int)uVar2 != 0) {
        if ((*(uint *)(param_1 + 0x250) >> 0x1d & 1) == 0) {
          uVar1 = *(uint *)(param_1 + 0x168) >> 10;
        }
        else {
          uVar1 = (uint)(((ulong)*(uint *)(param_1 + 0x168) ^ 0x200) >> 9);
        }
        if ((uVar1 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
          png_chunk_error(param_1,"CRC error");
        }
        png_chunk_warning(param_1,"CRC error");
        uVar2 = 1;
      }
      if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
        __stack_chk_fail();
      }
      return uVar2;
    }
    if (param_2 < 0x400) {
      png_crc_read(param_1,auStack_408,param_2);
      goto LAB_00968d94;
    }
    param_2 = param_2 - 0x400;
    png_crc_read(param_1,auStack_408,0x400);
  } while( true );
}

static lift_fn_register lift_reg_lift_c_png_crc_finish_868d28(0x868d28UL, (void *)static_cast<unsigned long (*)(long, uint)>(&lift_c_png_crc_finish));
