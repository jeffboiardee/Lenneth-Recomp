#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampDataSave @ 0x49194c

/* CMenuCampDataSave_CMenuCampDataSave(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampDataSave_CMenuCampDataSave(CMenuCampDataSave *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  undefined *puVar1;
  CMenuSave *this_00;
  
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc4128, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x1a;
  *(undefined **)self = puVar1 + 0x10;
                    /* try { // try from 0049197c to 00491993 has its CatchHandler @ 004919f0 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Data_Save");
  this_00 = (CMenuSave *)(lift_new(0x390));
                    /* try { // try from 00491998 to 0049199f has its CatchHandler @ 004919e0 */
  CMenuSave_CMenuSave(this_00,false);
  *(CMenuSave **)(((unsigned char *)self) + 0x78) = this_00;
  *(undefined4 *)(((unsigned char *)this_00) + 0x54) = 0;
  if (*(float *)(((unsigned char *)this_00) + 0x50) == 1.0) {
    *(undefined4 *)(((unsigned char *)this_00) + 0x50) = 0x3f666666;
  }
  ((unsigned char *)this_00)[0x4c] = (unsigned char)0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  return;
}


static lift_fn_register lift_reg_CMenuCampDataSave_CMenuCampDataSave(0x39194cUL, (void *)static_cast<void (*)(CMenuCampDataSave *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampDataSave_CMenuCampDataSave));
