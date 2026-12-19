#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_008f750c(undefined8 param_1,long param_2,long param_3) LIFT_C_LABEL("FUN_008f750c");
// FT_Remove_Module @ 0x8f8964

undefined8 FT_Remove_Module(long param_1,undefined8 *param_2)

{
  undefined8 *__dest;
  ulong uVar1;
  long lVar2;
  ulong *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  ulong *puVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  
  if (param_1 == 0) {
    return 0x21;
  }
  if (param_2 != (undefined8 *)0x0) {
    __dest = (undefined8 *)(param_1 + 0x18);
    puVar5 = (undefined8 *)(__dest + *(uint *)(param_1 + 0x14));
    if (__dest < (void *)puVar5) {
      puVar4 = (undefined8 *)(*(undefined8 **)(param_1 + 0x18));
      while( true ) {
        if (param_2 == puVar4) {
          *(uint *)(param_1 + 0x14) = *(uint *)(param_1 + 0x14) - 1;
          if (__dest < puVar5 + -1) {
            memmove(__dest,__dest + 1,((long)puVar5 + (-9 - (long)__dest) & 0xfffffffffffffff8U) + 8
                   );
          }
          puVar5[-1] = (undefined8)(0);
          puVar5 = (undefined8 *)param_2[1];
          uVar7 = param_2[2];
          puVar6 = (ulong *)*param_2;
          if (puVar5 == (undefined8 *)0x0) {
            uVar1 = *puVar6;
          }
          else {
            if (param_2 == (undefined8 *)puVar5[0x26]) {
              puVar5[0x26] = (undefined8)(0);
            }
            uVar1 = *puVar6;
            if (((uint)uVar1 >> 1 & 1) != 0) {
              uVar8 = *puVar5;
              lVar2 = (decltype(lVar2))FT_List_Find(puVar5 + 0x23,param_2);
              if (lVar2 == 0) {
                uVar1 = *(ulong *)*param_2;
              }
              else {
                if ((*(int *)(param_2[3] + 0x48) == 0x6f75746c) && (param_2[0xd] != 0)) {
                  lift_icall((void *)(*(long *)(param_2[3] + 0x70) + 0x28), (param_2[3] + 0x70));
                }
                FT_List_Remove(puVar5 + 0x23,lVar2);
                ft_mem_free(uVar8,lVar2);
                uVar8 = (decltype(uVar8))FT_Lookup_Renderer(puVar5,0x6f75746c,0);
                puVar3 = (ulong *)*param_2;
                puVar5[0x25] = (undefined8)(uVar8);
                uVar1 = *puVar3;
              }
            }
          }
          if (((uVar1 & 1) != 0) &&
             (FT_List_Finalize(param_2 + 4,FUN_008f750c,param_2[2],param_2),
             ((uint)*(undefined8 *)*param_2 >> 9 & 1) == 0)) {
            FT_GlyphLoader_Done(param_2[6]);
          }
          if ((void *)puVar6[7] != (void *)0x0) {
            lift_fcall((unsigned long)(puVar6[7]), param_2);
          }
          ft_mem_free(uVar7,param_2);
          return 0;
        }
        __dest = (undefined8 *)(__dest + 1);
        if ((void *)puVar5 <= __dest) break;
        puVar4 = (undefined8 *)*__dest;
      }
    }
  }
  return 0x22;
}


static lift_fn_register lift_reg_FT_Remove_Module(0x7f8964UL, (void *)static_cast<undefined8 (*)(long, undefined8 *)>(&FT_Remove_Module));
