#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~MovieImgToTexture @ 0x4d9c64

/* MovieImgToTexture_dtor() */

void __thiscall MovieImgToTexture_dtor(MovieImgToTexture *self)

{
  void *pvVar1;
  MovieImgToTexture *pMVar2;
  
  if (*(void **)self != (void *)0x0) {
    lift_delete(*(void **)self);
  }
  *(undefined8 *)self = 0;
  pMVar2 = (MovieImgToTexture *)(((unsigned char *)self) + 0x28);
  pvVar1 = *(void **)pMVar2;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)pMVar2 = 0;
  if (pvVar1 != (void *)0x0) {
    lift_delete(pvVar1);
  }
  pvVar1 = *(void **)(((unsigned char *)self) + 0x40);
  if (pvVar1 != (void *)0x0) {
    *(void **)(((unsigned char *)self) + 0x48) = pvVar1;
    lift_delete(pvVar1);
  }
  pvVar1 = *(void **)pMVar2;
  if (pvVar1 == (void *)0x0) {
    return;
  }
  *(void **)(((unsigned char *)self) + 0x30) = pvVar1;
  lift_delete(pvVar1);
  return;
}


static lift_fn_register lift_reg_MovieImgToTexture_dtor(0x3d9c64UL, (void *)static_cast<void (*)(MovieImgToTexture *)>(&MovieImgToTexture_dtor));
