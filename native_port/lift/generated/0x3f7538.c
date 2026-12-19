#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// release @ 0x3f7538

/* fine_lib_Lib_CRIMovieManager_release() */

void __thiscall fine_lib_Lib_CRIMovieManager_release(Lib_CRIMovieManager *self)

{
  long *plVar1;
  char cVar2;
  bool bVar3;
  long lVar4;
  long *plVar5;
  
  if (*(Player **)(((unsigned char *)self) + 8) != (Player *)0x0) {
    cricocos2d_mana_Player_stopAndWaitCompletion(*(Player **)(((unsigned char *)self) + 8));
    plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x10));
    *(undefined8 *)(((unsigned char *)self) + 8) = 0;
    *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
    if (plVar5 != (long *)0x0) {
      plVar1 = (long *)(plVar5 + 1);
      do {
        lVar4 = *plVar1;
        cVar2 = '\x01';
        bVar3 = (bool)ExclusiveMonitorPass(plVar1,0x10);
        if (bVar3) {
          *plVar1 = lVar4 + -1;
          cVar2 = ExclusiveMonitorsStatus();
        }
      } while (cVar2 != '\0');
      if (lVar4 == 0) {
        lift_icall((void *)(*plVar5 + 0x10), plVar5);
        std::__shared_weak_count::__release_weak();
      }
    }
    plVar5 = (long *)(*(long **)(((unsigned char *)self) + 0x18));
    if (plVar5 != (long *)0x0) {
      lift_icall((void *)(*plVar5 + 0x270), plVar5,*(undefined8 *)self,1);
      *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
    }
  }
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_CRIMovieManager_release(0x2f7538UL, (void *)static_cast<void (*)(Lib_CRIMovieManager *)>(&fine_lib_Lib_CRIMovieManager_release));
