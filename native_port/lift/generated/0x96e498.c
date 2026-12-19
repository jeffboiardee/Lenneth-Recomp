#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// png_set_tRNS @ 0x96e498

void lift_c_png_set_tRNS(long param_1,long param_2,void *param_3,int param_4,undefined8 *param_5) LIFT_C_LABEL("png_set_tRNS");
void lift_c_png_set_tRNS(long param_1,long param_2,void *param_3,int param_4,undefined8 *param_5)

{
  undefined2 uVar1;
  ushort uVar2;
  int iVar3;
  void *__dest;
  
  if (param_1 == 0) {
    return;
  }
  if (param_2 == 0) {
    return;
  }
  if (param_3 != (void *)0x0) {
    png_free_data(param_1,param_2,0x2000,0);
    __dest = (void *)png_malloc(param_1,0x100);
    *(void **)(param_2 + 0xb8) = __dest;
    *(void **)(param_1 + 0x330) = __dest;
    if (param_4 - 1U < 0x100) {
      memcpy(__dest,param_3,(long)param_4);
    }
  }
  uVar1 = (undefined2)param_4;
  if (param_5 == (undefined8 *)0x0) {
    *(undefined2 *)(param_2 + 0x22) = uVar1;
    if (param_4 == 0) {
      return;
    }
    goto LAB_0096e53c;
  }
  iVar3 = 1 << (ulong)(*(byte *)(param_2 + 0x24) & 0x1f);
  if (*(char *)(param_2 + 0x25) == '\0') {
    uVar2 = *(ushort *)(param_5 + 1);
joined_r0x0096e5c8:
    if (iVar3 < (int)(uint)uVar2) {
LAB_0096e584:
      png_warning(param_1,"tRNS chunk has out-of-range samples for bit_depth");
    }
  }
  else if (*(char *)(param_2 + 0x25) == '\x02') {
    if (((int)(uint)*(ushort *)((long)param_5 + 2) <= iVar3) &&
       ((int)(uint)*(ushort *)((long)param_5 + 4) <= iVar3)) {
      uVar2 = *(ushort *)((long)param_5 + 6);
      goto joined_r0x0096e5c8;
    }
    goto LAB_0096e584;
  }
  *(undefined8 *)(param_2 + 0xc0) = *param_5;
  if (param_4 == 0) {
    uVar1 = 1;
  }
  *(undefined2 *)(param_2 + 200) = *(undefined2 *)(param_5 + 1);
  *(undefined2 *)(param_2 + 0x22) = uVar1;
LAB_0096e53c:
  *(uint *)(param_2 + 8) = *(uint *)(param_2 + 8) | 0x10;
  *(uint *)(param_2 + 0x11c) = *(uint *)(param_2 + 0x11c) | 0x2000;
  return;
}

static lift_fn_register lift_reg_lift_c_png_set_tRNS_86e498(0x86e498UL, (void *)static_cast<void (*)(long, long, void *, int, undefined8 *)>(&lift_c_png_set_tRNS));
