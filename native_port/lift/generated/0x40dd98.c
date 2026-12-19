#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// releseReference @ 0x40dd98

/* ss_EffectCache_releseReference() */

void __thiscall ss_EffectCache_releseReference(EffectCache *self)

{
  bool bVar1;
  long *plVar2;
  long *plVar3;
  long *plVar4;
  EffectCache *pEVar5;
  EffectCache *pEVar6;
  long *plVar7;
  long *plVar8;
  ulong uVar9;
  long lVar10;
  ulong uVar11;
  
  pEVar5 = (EffectCache *)(*(EffectCache **)self);
  while (((unsigned char *)self) + 8 != (unsigned char *)pEVar5) {
    plVar8 = (long *)(*(long **)(((unsigned char *)pEVar5) + 0x38));
    if (plVar8 != (long *)0x0) {
      plVar4 = (long *)plVar8[2];
      if ((long *)plVar8[3] != plVar4) {
        uVar9 = 0;
        do {
          lVar10 = plVar4[uVar9];
          plVar4 = (long *)(*(long **)(lVar10 + 0x40));
          plVar3 = (long *)(*(long **)(lVar10 + 0x48));
          if (plVar3 != plVar4) {
            uVar11 = 0;
            plVar2 = (long *)*plVar4;
            plVar7 = (long *)(plVar3);
            while( true ) {
              plVar3 = (long *)(plVar4);
              if (plVar2 != (long *)0x0) {
                lift_icall((void *)(*plVar2 + 8), (void *)plVar2);
                plVar3 = (long *)(*(long **)(lVar10 + 0x40));
                plVar7 = (long *)(*(long **)(lVar10 + 0x48));
              }
              uVar11 = uVar11 + 1;
              if ((ulong)((long)plVar7 - (long)plVar3 >> 3) <= uVar11) break;
              plVar2 = (long *)plVar3[uVar11];
              plVar4 = (long *)(plVar3);
            }
          }
          *(long **)(lVar10 + 0x48) = plVar3;
          plVar4 = (long *)plVar8[2];
          uVar9 = uVar9 + 1;
        } while (uVar9 < (ulong)(plVar8[3] - (long)plVar4 >> 3));
        if (plVar8[3] - (long)plVar4 != 0) {
          if ((long *)*plVar4 != (long *)0x0) {
            lift_icall((void *)(*(long *)*plVar4 + 8), *plVar4);
            plVar4 = (long *)plVar8[2];
          }
          plVar8[3] = (long)plVar4;
        }
      }
      plVar8[1] = 0;
      lift_icall((void *)(*plVar8 + 8), plVar8);
    }
    pEVar6 = (EffectCache *)(*(EffectCache **)(((unsigned char *)pEVar5) + 8));
    if (*(EffectCache **)(((unsigned char *)pEVar5) + 8) == (EffectCache *)0x0) {
      pEVar6 = (EffectCache *)(((unsigned char *)pEVar5) + 0x10);
      bVar1 = *(EffectCache **)*(EffectCache **)pEVar6 != pEVar5;
      pEVar5 = (EffectCache *)(*(EffectCache **)pEVar6);
      if (bVar1) {
        do {
          lVar10 = *(long *)pEVar6;
          pEVar6 = (EffectCache *)(lVar10 + 0x10);
          pEVar5 = (EffectCache *)(*(EffectCache **)pEVar6);
        } while (*(long *)*(EffectCache **)pEVar6 != lVar10);
      }
    }
    else {
      do {
        pEVar5 = (EffectCache *)(pEVar6);
        pEVar6 = (EffectCache *)(*(EffectCache **)pEVar5);
      } while (pEVar6 != (EffectCache *)0x0);
    }
  }
  lift_tree_destroy((void
             *)self,*(__tree_node **)(((unsigned char *)self) + 8));
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(EffectCache **)self = (decltype(self))(((unsigned char *)self) + 8);
  return;
}


static lift_fn_register lift_reg_ss_EffectCache_releseReference(0x30dd98UL, (void *)static_cast<void (*)(EffectCache *)>(&ss_EffectCache_releseReference));
