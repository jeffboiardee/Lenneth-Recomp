#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// clear @ 0x837924

/* cocos2d_AutoreleasePool_clear() */

void __thiscall cocos2d_AutoreleasePool_clear(AutoreleasePool *self)

{
  undefined8 *puVar1;
  undefined8 *puVar2;
  undefined8 *puVar3;
  
  puVar1 = (undefined8 *)(*(undefined8 **)self);
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 8));
  *(undefined8 *)self = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  if (puVar1 != puVar2) {
    puVar3 = (undefined8 *)(puVar1);
    do {
                    /* try { // try from 00837950 to 00837953 has its CatchHandler @ 00837988 */
      cocos2d_Ref_release((Ref *)*puVar3);
      puVar3 = (undefined8 *)(puVar3 + 1);
    } while (puVar2 != puVar3);
  }
  if (puVar1 == (undefined8 *)0x0) {
    return;
  }
  lift_delete(puVar1);
  return;
}


static lift_fn_register lift_reg_cocos2d_AutoreleasePool_clear(0x737924UL, (void *)static_cast<void (*)(AutoreleasePool *)>(&cocos2d_AutoreleasePool_clear));
