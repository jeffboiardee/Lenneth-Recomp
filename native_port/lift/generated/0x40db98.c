#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// releseReference @ 0x40db98

/* ss_AnimeCache_releseReference() */

void __thiscall ss_AnimeCache_releseReference(AnimeCache *self)

{
  bool bVar1;
  AnimeCache *pAVar2;
  AnimeCache *pAVar3;
  long lVar4;
  byte *pbVar5;
  
  pAVar2 = (AnimeCache *)(*(AnimeCache **)self);
  while (((unsigned char *)self) + 8 != (unsigned char *)pAVar2) {
    pbVar5 = (byte *)(*(byte **)(((unsigned char *)pAVar2) + 0x38));
    if (pbVar5 != (byte *)0x0) {
      if ((pbVar5[0x18] & 1) != 0) {
        lift_delete(*(void **)(pbVar5 + 0x28));
      }
      if ((*pbVar5 & 1) != 0) {
        lift_delete(*(void **)(pbVar5 + 0x10));
      }
      lift_delete(pbVar5);
      *(undefined8 *)(((unsigned char *)pAVar2) + 0x38) = 0;
    }
    pAVar3 = (AnimeCache *)(*(AnimeCache **)(((unsigned char *)pAVar2) + 8));
    if (*(AnimeCache **)(((unsigned char *)pAVar2) + 8) == (AnimeCache *)0x0) {
      pAVar3 = (AnimeCache *)(((unsigned char *)pAVar2) + 0x10);
      bVar1 = *(AnimeCache **)*(AnimeCache **)pAVar3 != pAVar2;
      pAVar2 = (AnimeCache *)(*(AnimeCache **)pAVar3);
      if (bVar1) {
        do {
          lVar4 = *(long *)pAVar3;
          pAVar3 = (AnimeCache *)(lVar4 + 0x10);
          pAVar2 = (AnimeCache *)(*(AnimeCache **)pAVar3);
        } while (*(long *)*(AnimeCache **)pAVar3 != lVar4);
      }
    }
    else {
      do {
        pAVar2 = (AnimeCache *)(pAVar3);
        pAVar3 = (AnimeCache *)(*(AnimeCache **)pAVar2);
      } while (pAVar3 != (AnimeCache *)0x0);
    }
  }
  lift_tree_destroy((void
             *)self,*(__tree_node **)(((unsigned char *)self) + 8));
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(AnimeCache **)self = (decltype(self))(((unsigned char *)self) + 8);
  return;
}


static lift_fn_register lift_reg_ss_AnimeCache_releseReference(0x30db98UL, (void *)static_cast<void (*)(AnimeCache *)>(&ss_AnimeCache_releseReference));
