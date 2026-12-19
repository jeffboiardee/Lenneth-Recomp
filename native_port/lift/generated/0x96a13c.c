#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_tRNS @ 0x96a13c

void lift_c_png_handle_tRNS(long param_1,long param_2,uint param_3) LIFT_C_LABEL("png_handle_tRNS");
void lift_c_png_handle_tRNS(long param_1,long param_2,uint param_3)

{
  uint uVar1;
  char cVar2;
  int iVar3;
  undefined1 local_110;
  undefined1 local_10f;
  undefined1 local_10e;
  undefined1 local_10d;
  undefined1 local_10c;
  undefined1 local_10b;
  undefined1 auStack_108 [256];
  long local_8;
  
  uVar1 = *(uint *)(param_1 + 0x164);
  local_8 = *(long *)PTR___stack_chk_guard_00bc13f8;
  if ((uVar1 & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((uVar1 >> 2 & 1) != 0) {
LAB_0096a21c:
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
    goto LAB_0096a1b0;
  }
  if ((param_2 != 0) && ((*(uint *)(param_2 + 8) >> 4 & 1) != 0)) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"duplicate");
    goto LAB_0096a1b0;
  }
  cVar2 = *(char *)(param_1 + 0x2af);
  if (cVar2 == '\0') {
    if (param_3 == 2) {
      png_crc_read(param_1,&local_110,2);
      *(undefined2 *)(param_1 + 0x2a8) = 1;
      *(ushort *)(param_1 + 0x340) = CONCAT11(local_110,local_10f);
LAB_0096a2ec:
      iVar3 = png_crc_finish(param_1,0);
      if (iVar3 == 0) {
        png_set_tRNS(param_1,param_2,auStack_108,*(undefined2 *)(param_1 + 0x2a8),param_1 + 0x338);
      }
      else {
        *(undefined2 *)(param_1 + 0x2a8) = 0;
      }
      goto LAB_0096a1b0;
    }
  }
  else if (cVar2 == '\x02') {
    if (param_3 == 6) {
      png_crc_read(param_1,&local_110,6);
      *(ushort *)(param_1 + 0x33a) = CONCAT11(local_110,local_10f);
      *(undefined2 *)(param_1 + 0x2a8) = 1;
      *(ushort *)(param_1 + 0x33c) = CONCAT11(local_10e,local_10d);
      *(ushort *)(param_1 + 0x33e) = CONCAT11(local_10c,local_10b);
      goto LAB_0096a2ec;
    }
  }
  else {
    if (cVar2 != '\x03') {
      png_crc_finish(param_1,param_3);
      png_chunk_benign_error(param_1,"invalid with alpha channel");
      goto LAB_0096a1b0;
    }
    if ((uVar1 >> 1 & 1) == 0) goto LAB_0096a21c;
    if ((param_3 <= *(ushort *)(param_1 + 0x2a0)) && (param_3 - 1 < 0x100)) {
      png_crc_read(param_1,auStack_108,param_3);
      *(short *)(param_1 + 0x2a8) = (short)param_3;
      goto LAB_0096a2ec;
    }
  }
  png_crc_finish(param_1,param_3);
  png_chunk_benign_error(param_1,"invalid");
LAB_0096a1b0:
  if (local_8 != *(long *)PTR___stack_chk_guard_00bc13f8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_tRNS_86a13c(0x86a13cUL, (void *)static_cast<void (*)(long, long, uint)>(&lift_c_png_handle_tRNS));
