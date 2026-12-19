#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampOption @ 0x49539c

/* CMenuCampOption_CMenuCampOption(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampOption_CMenuCampOption(CMenuCampOption *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  undefined *puVar1;
  CMenuOption *this_00;
  long lVar2;
  
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc5dd8, 0, 8);
  *(unsigned char *)((char *)((unsigned char *)self) + 0x88) = 0x0;
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x1c;
  *(undefined **)self = puVar1 + 0x10;
                    /* try { // try from 004953d0 to 004953e7 has its CatchHandler @ 00495450 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Option");
  this_00 = (CMenuOption *)(lift_new(0x1a0));
                    /* try { // try from 004953ec to 004953ef has its CatchHandler @ 00495440 */
  CMenuOption_CMenuOption(this_00);
  *(CMenuOption **)(((unsigned char *)self) + 0x80) = this_00;
                    /* try { // try from 004953f4 to 004953fb has its CatchHandler @ 00495450 */
  CMenuOption_InitCamp(this_00);
  lVar2 = *(long *)(((unsigned char *)self) + 0x80);
  *(undefined4 *)(lVar2 + 0x54) = 0;
  if (*(float *)(lVar2 + 0x50) == 1.0) {
    *(undefined4 *)(lVar2 + 0x50) = 0x3f666666;
  }
  *(undefined1 *)(lVar2 + 0x4c) = 1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x88) = 0x0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  return;
}


static lift_fn_register lift_reg_CMenuCampOption_CMenuCampOption(0x39539cUL, (void *)static_cast<void (*)(CMenuCampOption *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampOption_CMenuCampOption));
