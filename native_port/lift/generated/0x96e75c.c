#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_unknown_chunks @ 0x96e75c

void lift_c_png_set_unknown_chunks(long param_1,long param_2,undefined4 *param_3,int param_4) LIFT_C_LABEL("png_set_unknown_chunks");
void lift_c_png_set_unknown_chunks(long param_1,long param_2,undefined4 *param_3,int param_4)

{
  undefined4 *puVar1;
  byte bVar2;
  long lVar3;
  void *__dest;
  byte bVar4;
  undefined4 *puVar5;
  size_t __n;
  
  if ((((param_1 != 0) && (param_2 != 0)) && (0 < param_4)) && (param_3 != (undefined4 *)0x0)) {
    lVar3 = (decltype(lVar3))png_realloc_array(param_1,*(undefined8 *)(param_2 + 0x120),
                              *(undefined4 *)(param_2 + 0x128),param_4,0x20);
    if (lVar3 == 0) {
      png_chunk_report(param_1,"too many unknown chunks",1);
      return;
    }
    png_free(param_1,*(undefined8 *)(param_2 + 0x120));
    *(long *)(param_2 + 0x120) = lVar3;
    puVar1 = (undefined4 *)(param_3 + ((ulong)(param_4 - 1) + 1) * 8);
    puVar5 = (undefined4 *)(lVar3 + (long)*(int *)(param_2 + 0x128) * 0x20);
    *(uint *)(param_2 + 0x11c) = *(uint *)(param_2 + 0x11c) | 0x200;
    do {
      bVar2 = *(byte *)(param_3 + 6);
      *puVar5 = *param_3;
      *(undefined1 *)(puVar5 + 1) = 0;
      if ((bVar2 & 0xb) == 0) {
        if ((*(uint *)(param_1 + 0x164) >> 0xf & 1) != 0) {
LAB_0096e818:
                    /* WARNING: Subroutine does not return */
          png_error(param_1,"invalid location in png_set_unknown_chunks");
        }
        png_app_warning(param_1,"png_set_unknown_chunks now expects a valid location");
        bVar2 = *(byte *)(param_1 + 0x164);
        if ((bVar2 & 0xb) == 0) goto LAB_0096e818;
      }
      bVar2 = bVar2 & 0xb;
      bVar4 = -bVar2 & bVar2;
      if (bVar2 != bVar4) {
        do {
          bVar2 = bVar2 & (bVar4 ^ 0xff);
          bVar4 = -bVar2 & bVar2;
        } while (bVar4 != bVar2);
      }
      lVar3 = *(long *)(param_3 + 4);
      *(byte *)(puVar5 + 6) = bVar2;
      if (lVar3 == 0) {
        *(undefined8 *)(puVar5 + 2) = 0;
        *(undefined8 *)(puVar5 + 4) = 0;
LAB_0096e878:
        puVar5 = (undefined4 *)(puVar5 + 8);
        *(int *)(param_2 + 0x128) = *(int *)(param_2 + 0x128) + 1;
      }
      else {
        __dest = (void *)png_malloc_base(param_1);
        *(void **)(puVar5 + 2) = __dest;
        if (__dest != (void *)0x0) {
          __n = *(size_t *)(param_3 + 4);
          memcpy(__dest,*(void **)(param_3 + 2),__n);
          *(size_t *)(puVar5 + 4) = __n;
          goto LAB_0096e878;
        }
        png_chunk_report(param_1,"unknown chunk: out of memory",1);
      }
      param_3 = param_3 + 8;
    } while (param_3 != puVar1);
  }
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_unknown_chunks_86e75c(0x86e75cUL, (void *)static_cast<void (*)(long, long, undefined4 *, int)>(&lift_c_png_set_unknown_chunks));
