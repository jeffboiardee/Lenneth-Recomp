#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FileUtils @ 0x825414

/* cocos2d_FileUtils_FileUtils() */

void __thiscall cocos2d_FileUtils_FileUtils(FileUtils *self)

{
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bc2cb8) + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x10) = 0;
  *(undefined8 *)(((unsigned char *)self) + 8) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x28) = 0x3f800000;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x48) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x40) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x68) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x60) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x78) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x70) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x88) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x80) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x90) = 0;
  *(undefined4 *)(((unsigned char *)self) + 0x98) = 0x3f800000;
                    /* try { // try from 00825474 to 0082547f has its CatchHandler @ 00825494 */
  lift_string_lift_string
            ((lift_string *)
             (((unsigned char *)self) + 0xa0),"");
  return;
}


static lift_fn_register lift_reg_cocos2d_FileUtils_FileUtils(0x725414UL, (void *)static_cast<void (*)(FileUtils *)>(&cocos2d_FileUtils_FileUtils));
