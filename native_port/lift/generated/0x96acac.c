#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_sCAL @ 0x96acac

void lift_c_png_handle_sCAL(long param_1,long param_2,uint param_3) LIFT_C_LABEL("png_handle_sCAL");
void lift_c_png_handle_sCAL(long param_1,long param_2,uint param_3)

{
  char *pcVar1;
  ulong uVar2;
  int iVar3;
  char *pcVar4;
  ulong uVar5;
  uint local_c;
  ulong local_8;
  
  if ((*(uint *)(param_1 + 0x164) & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"missing IHDR");
  }
  if ((*(uint *)(param_1 + 0x164) >> 2 & 1) != 0) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"out of place");
    return;
  }
  if ((param_2 != 0) && ((*(uint *)(param_2 + 8) >> 0xe & 1) != 0)) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"duplicate");
    return;
  }
  if (param_3 < 4) {
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"invalid");
    return;
  }
  pcVar4 = (char *)(*(char **)(param_1 + 0x4d0));
  uVar5 = (ulong)(param_3 + 1);
  if (pcVar4 != (char *)0x0) {
    if (uVar5 <= *(ulong *)(param_1 + 0x4d8)) goto LAB_0096ad38;
    *(undefined8 *)(param_1 + 0x4d0) = 0;
    *(undefined8 *)(param_1 + 0x4d8) = 0;
    png_free(param_1,pcVar4);
  }
  pcVar4 = (char *)png_malloc_base(param_1,uVar5);
  if (pcVar4 == (char *)0x0) {
    png_chunk_benign_error(param_1,"out of memory");
    png_crc_finish(param_1,param_3);
    return;
  }
  *(char **)(param_1 + 0x4d0) = pcVar4;
  *(ulong *)(param_1 + 0x4d8) = uVar5;
LAB_0096ad38:
  uVar5 = (ulong)param_3;
  png_crc_read(param_1,pcVar4);
  pcVar4[uVar5] = '\0';
  iVar3 = png_crc_finish(param_1,0);
  if (iVar3 == 0) {
    if ((byte)(*pcVar4 - 1U) < 2) {
      local_8 = 1;
      local_c = 0;
      iVar3 = png_check_fp_number(pcVar4,uVar5,&local_c,&local_8);
      if (((iVar3 != 0) && (local_8 < uVar5)) &&
         (uVar2 = local_8 + 1, pcVar1 = pcVar4 + local_8, local_8 = uVar2, *pcVar1 == '\0')) {
        if ((local_c & 0x188) != 0x108) {
          png_chunk_benign_error(param_1,"non-positive width");
          return;
        }
        local_c = 0;
        iVar3 = png_check_fp_number(pcVar4,uVar5,&local_c,&local_8);
        if ((iVar3 == 0) || (uVar5 != local_8)) {
          png_chunk_benign_error(param_1,"bad height format");
          return;
        }
        if ((local_c & 0x188) == 0x108) {
          png_set_sCAL_s(param_1,param_2,*pcVar4,pcVar4 + 1,pcVar4 + uVar2);
          return;
        }
        png_chunk_benign_error(param_1,"non-positive height");
        return;
      }
      png_chunk_benign_error(param_1,"bad width format");
    }
    else {
      png_chunk_benign_error(param_1,"invalid unit");
    }
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_sCAL_86acac(0x86acacUL, (void *)static_cast<void (*)(long, long, uint)>(&lift_c_png_handle_sCAL));
