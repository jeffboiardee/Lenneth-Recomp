#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FieldScene @ 0x41bf84

/* FieldScene_FieldScene() */

void __thiscall FieldScene_FieldScene(FieldScene *self)

{
  undefined *puVar1;
  CValkyrieFieldApp *this_00;
  
  *(undefined4 *)(((unsigned char *)self) + 0x10) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc26a8, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x50) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x30) = 0;
  *(undefined **)self = puVar1 + 0x10;
  *(undefined8 *)(((unsigned char *)self) + 0x45) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x3d) = 0;
                    /* try { // try from 0041bfb8 to 0041bfbf has its CatchHandler @ 0041bfec */
  this_00 = (CValkyrieFieldApp *)(lift_new(0x40));
                    /* try { // try from 0041bfc4 to 0041bfc7 has its CatchHandler @ 0041bfd8 */
  Field_CValkyrieFieldApp_CValkyrieFieldApp(this_00);
  *(CValkyrieFieldApp **)(((unsigned char *)self) + 0x18) = this_00;
  return;
}


static lift_fn_register lift_reg_FieldScene_FieldScene(0x31bf84UL, (void *)static_cast<void (*)(FieldScene *)>(&FieldScene_FieldScene));
