#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// _preloadJavaDownloaderClass @ 0x7ebd28

/* lift_c_cocos2d_network__preloadJavaDownloaderClass() */

void cocos2d_network__preloadJavaDownloaderClass__0x7ebd28(void) LIFT_C_LABEL("cocos2d_network__preloadJavaDownloaderClass__0x7ebd28");
/* lift_c_cocos2d_network__preloadJavaDownloaderClass() */

void cocos2d_network__preloadJavaDownloaderClass__0x7ebd28(void)

{
  char cVar1;
  int iVar2;
  long *plVar3;
  long lVar4;
  
  if (DAT_00d87264 != '\0') {
    return;
  }
  plVar3 = (long *)cocos2d_JniHelper_getEnv();
  lVar4 = lift_icall((void *)(*plVar3 + 0x30), plVar3,"org/cocos2dx/lib/Cocos2dxDownloader");
  if (lVar4 != 0) {
    iVar2 = lift_icall((void *)(*plVar3 + 0x6b8), plVar3,lVar4,&PTR_s_nativeOnProgress_00c14ab8,2);
    if (iVar2 == 0) {
      DAT_00d87264 = 1;
      return;
    }
    cVar1 = lift_icall((void *)(*plVar3 + 0x720), plVar3);
    if (cVar1 != '\0') {
      lift_icall((void *)(*plVar3 + 0x88), plVar3);
    }
  }
  DAT_00d87264 = 0;
  return;
}


static lift_fn_register lift_reg_cocos2d_network__preloadJavaDownloaderClass__0x7ebd28(0x6ebd28UL, reinterpret_cast<void *>(&cocos2d_network__preloadJavaDownloaderClass__0x7ebd28));
