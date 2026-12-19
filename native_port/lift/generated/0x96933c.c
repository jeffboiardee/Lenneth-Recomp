#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_sBIT @ 0x96933c

void lift_c_png_handle_sBIT(long param_1,long param_2,uint param_3) LIFT_C_LABEL("png_handle_sBIT");
void lift_c_png_handle_sBIT(long param_1,long param_2,uint param_3)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  byte bVar4;
  byte local_8;
  byte local_7;
  byte local_6;
  byte local_5;
  
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) & 6) != 0) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
    return;
  }
  if ((param_2 != 0) && ((*(uint *)(param_2 + 8) >> 1 & 1) != 0)) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"duplicate");
    return;
  }
  if (*(char *)(param_1 + 0x2af) == '\x03') {
    bVar4 = 8;
    bVar1 = 3;
  }
  else {
    bVar1 = *(byte *)(param_1 + 0x2b3);
    bVar4 = *(byte *)(param_1 + 0x2b0);
  }
  uVar3 = (uint)bVar1;
  if ((param_3 != uVar3) || (4 < param_3)) {
    png_chunk_benign_error(param_1,"invalid");
    png_crc_finish(param_1,param_3);
    return;
  }
  local_8 = bVar4;
  local_7 = bVar4;
  local_6 = bVar4;
  local_5 = bVar4;
  png_crc_read(param_1,&local_8,uVar3);
  iVar2 = png_crc_finish(param_1,0);
  if (iVar2 == 0) {
    if ((uVar3 == 0) ||
       (((local_8 <= bVar4 && (local_8 != 0)) &&
        ((uVar3 < 2 ||
         (((local_7 != 0 && (local_7 <= bVar4)) &&
          ((uVar3 == 2 ||
           (((local_6 != 0 && (local_6 <= bVar4)) &&
            ((uVar3 == 3 || ((local_5 != 0 && (local_5 <= bVar4)))))))))))))))) {
      if ((*(byte *)(param_1 + 0x2af) >> 1 & 1) == 0) {
        *(byte *)(param_1 + 0x323) = local_8;
        *(byte *)(param_1 + 800) = local_8;
        *(byte *)(param_1 + 0x321) = local_8;
        *(byte *)(param_1 + 0x322) = local_8;
        *(byte *)(param_1 + 0x324) = local_7;
      }
      else {
        *(byte *)(param_1 + 800) = local_8;
        *(byte *)(param_1 + 0x321) = local_7;
        *(byte *)(param_1 + 0x322) = local_6;
        *(byte *)(param_1 + 0x324) = local_5;
      }
      png_set_sBIT(param_1,param_2,param_1 + 800);
    }
    else {
      png_chunk_benign_error(param_1,"invalid");
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_sBIT_86933c(0x86933cUL, (void *)static_cast<void (*)(long, long, uint)>(&lift_c_png_handle_sBIT));
