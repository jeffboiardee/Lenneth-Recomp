#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_008f4728(undefined8 param_1,long param_2,long param_3) LIFT_C_LABEL("FUN_008f4728");
// FUN_008f750c @ 0x8f750c

void FUN_008f750c(undefined8 param_1,long param_2,long param_3) LIFT_C_LABEL("FUN_008f750c");
void FUN_008f750c(undefined8 param_1,long param_2,long param_3)

{
  int iVar1;
  long *plVar2;
  code *pcVar3;
  long lVar4;
  int iVar5;
  long lVar6;
  undefined8 uVar7;
  
  lVar6 = *(long *)(param_3 + 0x18);
  if (*(void **)(param_2 + 0xe0) != (void *)0x0) {
    lift_icall((void *)(param_2 + 0xe0), *(undefined8 *)(param_2 + 0xd8));
  }
  while (*(long *)(param_2 + 0x98) != 0) {
    FT_Done_GlyphSlot();
  }
  FT_List_Finalize(param_2 + 200,FUN_008f4728,param_1,param_3);
  *(undefined8 *)(param_2 + 0xa0) = 0;
  if (*(void **)(param_2 + 0x60) != (void *)0x0) {
    lift_icall((void *)(param_2 + 0x60), param_2);
  }
  lVar4 = 0;
  iVar5 = 0;
  if (0 < *(int *)(param_2 + 0x48)) {
    do {
      iVar5 = iVar5 + 1;
      plVar2 = (long *)(*(long **)(*(long *)(param_2 + 0x50) + lVar4));
      uVar7 = *(undefined8 *)(*plVar2 + 0xb8);
      if (*(void **)(plVar2[2] + 0x10) != (void *)0x0) {
        lift_icall((void *)(plVar2[2] + 0x10), plVar2);
      }
      ft_mem_free(uVar7,plVar2);
      iVar1 = *(int *)(param_2 + 0x48);
      *(undefined8 *)(*(long *)(param_2 + 0x50) + lVar4) = 0;
      lVar4 = lVar4 + 8;
    } while (iVar5 < iVar1);
  }
  ft_mem_free(param_1,*(undefined8 *)(param_2 + 0x50));
  pcVar3 = (code *)(*(void **)(lVar6 + 0x68));
  *(undefined8 *)(param_2 + 0x50) = 0;
  *(undefined4 *)(param_2 + 0x48) = 0;
  if (pcVar3 != (void *)0x0) {
    lift_fcall((unsigned long)((unsigned long)pcVar3), param_2);
  }
  FT_Stream_Free(*(undefined8 *)(param_2 + 0xc0),*(ulong *)(param_2 + 0x10) >> 10 & 1);
  *(undefined8 *)(param_2 + 0xc0) = 0;
  if (*(long *)(param_2 + 0xf0) != 0) {
    ft_mem_free(param_1);
    *(undefined8 *)(param_2 + 0xf0) = 0;
  }
  ft_mem_free(param_1,param_2);
  return;
}


static lift_fn_register lift_reg_FUN_008f750c(0x7f750cUL, (void *)static_cast<void (*)(undefined8, long, long)>(&FUN_008f750c));
