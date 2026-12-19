#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_handle_unknown @ 0x96b7c0

void lift_c_png_handle_unknown(long param_1,undefined8 param_2,uint param_3,int param_4) LIFT_C_LABEL("png_handle_unknown");
void lift_c_png_handle_unknown(long param_1,undefined8 param_2,uint param_3,int param_4)

{
  undefined4 uVar1;
  bool bVar2;
  int iVar3;
  ulong uVar4;
  long lVar5;
  
  if (*(long *)(param_1 + 0x430) == 0) {
    if (param_4 == 0) {
      param_4 = *(int *)(param_1 + 0x438);
    }
    if ((param_4 == 3) || ((param_4 == 2 && ((*(uint *)(param_1 + 0x250) >> 0x1d & 1) != 0)))) {
      if (*(long *)(param_1 + 0x4b0) != 0) {
        png_free(param_1);
        *(undefined8 *)(param_1 + 0x4b0) = 0;
      }
      uVar4 = *(ulong *)(param_1 + 0x4a0);
      if ((uVar4 - 1 < 0xfffffffffffffffd || uVar4 == 0xfffffffffffffffe) && (uVar4 < param_3)) {
        if (param_3 != 0) goto LAB_0096b81c;
      }
      else {
        uVar1 = *(undefined4 *)(param_1 + 0x250);
        *(char *)(param_1 + 0x4a8) = (char)((uint)uVar1 >> 0x18);
        *(char *)(param_1 + 0x4a9) = (char)((uint)uVar1 >> 0x10);
        *(char *)(param_1 + 0x4aa) = (char)((uint)uVar1 >> 8);
        *(char *)(param_1 + 0x4ab) = (char)uVar1;
        *(undefined1 *)(param_1 + 0x4ac) = 0;
        *(ulong *)(param_1 + 0x4b8) = (ulong)param_3;
        *(char *)(param_1 + 0x4c0) = (char)*(undefined4 *)(param_1 + 0x164);
        if (param_3 == 0) {
          *(undefined8 *)(param_1 + 0x4b0) = 0;
        }
        else {
          lVar5 = (decltype(lVar5))png_malloc_warn(param_1);
          *(long *)(param_1 + 0x4b0) = lVar5;
          if (lVar5 == 0) goto LAB_0096b81c;
          png_crc_read(param_1,lVar5);
        }
      }
      png_crc_finish(param_1,0);
LAB_0096b8b4:
      if (param_4 != 3) goto LAB_0096b918;
LAB_0096b8c0:
      bVar2 = false;
      iVar3 = *(int *)(param_1 + 0x49c);
      if (iVar3 != 1) {
        if (iVar3 != 0) {
          if (iVar3 == 2) {
            *(undefined4 *)(param_1 + 0x49c) = 1;
            png_chunk_benign_error(param_1,"no space in chunk cache");
            goto LAB_0096b920;
          }
          *(int *)(param_1 + 0x49c) = iVar3 + -1;
        }
        bVar2 = true;
        png_set_unknown_chunks(param_1,param_2,param_1 + 0x4a8);
        if (*(long *)(param_1 + 0x4b0) == 0) {
          return;
        }
        goto LAB_0096b928;
      }
    }
    else {
      png_crc_finish(param_1,param_3);
LAB_0096b918:
      bVar2 = false;
      if (param_4 == 2) {
LAB_0096b9e4:
        bVar2 = false;
        if ((*(uint *)(param_1 + 0x250) >> 0x1d & 1) != 0) goto LAB_0096b8c0;
      }
    }
LAB_0096b920:
    if (*(long *)(param_1 + 0x4b0) != 0) goto LAB_0096b928;
  }
  else {
    if (*(long *)(param_1 + 0x4b0) != 0) {
      png_free();
      *(undefined8 *)(param_1 + 0x4b0) = 0;
    }
    uVar4 = *(ulong *)(param_1 + 0x4a0);
    if ((0xfffffffffffffffc < uVar4 - 1 && uVar4 != 0xfffffffffffffffe) || (param_3 <= uVar4)) {
      uVar1 = *(undefined4 *)(param_1 + 0x250);
      *(char *)(param_1 + 0x4a8) = (char)((uint)uVar1 >> 0x18);
      *(char *)(param_1 + 0x4a9) = (char)((uint)uVar1 >> 0x10);
      *(char *)(param_1 + 0x4aa) = (char)((uint)uVar1 >> 8);
      *(char *)(param_1 + 0x4ab) = (char)uVar1;
      *(undefined1 *)(param_1 + 0x4ac) = 0;
      *(ulong *)(param_1 + 0x4b8) = (ulong)param_3;
      *(char *)(param_1 + 0x4c0) = (char)*(undefined4 *)(param_1 + 0x164);
      if (param_3 == 0) {
        *(undefined8 *)(param_1 + 0x4b0) = 0;
      }
      else {
        lVar5 = (decltype(lVar5))png_malloc_warn(param_1);
        *(long *)(param_1 + 0x4b0) = lVar5;
        if (lVar5 == 0) goto LAB_0096b81c;
        png_crc_read(param_1,lVar5);
      }
LAB_0096b884:
      png_crc_finish(param_1,0);
      iVar3 = lift_icall((void *)(param_1 + 0x430), param_1,param_1 + 0x4a8);
      if (iVar3 < 0) {
                    /* WARNING: Subroutine does not return */
        png_chunk_error(param_1,"error in user chunk");
      }
      if (iVar3 == 0) {
        if (1 < param_4) goto LAB_0096b8b4;
        if (*(int *)(param_1 + 0x438) < 2) {
          png_chunk_warning(param_1,"Saving unknown chunk:");
          png_app_warning(param_1,
                          "forcing save of an unhandled chunk; please call png_set_keep_unknown_chunks"
                         );
        }
        goto LAB_0096b9e4;
      }
      bVar2 = true;
      goto LAB_0096b920;
    }
    if (param_3 == 0) goto LAB_0096b884;
LAB_0096b81c:
    bVar2 = false;
    png_crc_finish(param_1,param_3);
    png_chunk_benign_error(param_1,"unknown chunk exceeds memory limits");
    if (*(long *)(param_1 + 0x4b0) == 0) {
      *(undefined8 *)(param_1 + 0x4b0) = 0;
      goto LAB_0096b938;
    }
LAB_0096b928:
    png_free(param_1);
  }
  *(undefined8 *)(param_1 + 0x4b0) = 0;
  if (bVar2) {
    return;
  }
LAB_0096b938:
  if ((*(uint *)(param_1 + 0x250) >> 0x1d & 1) == 0) {
                    /* WARNING: Subroutine does not return */
    png_chunk_error(param_1,"unhandled critical chunk");
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_handle_unknown_86b7c0(0x86b7c0UL, (void *)static_cast<void (*)(long, undefined8, uint, int)>(&lift_c_png_handle_unknown));
