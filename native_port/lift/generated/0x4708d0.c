#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// CMenuCampDataLoad @ 0x4708d0

/* CMenuCampDataLoad_CMenuCampDataLoad(CMenuCampMain*, CampDataBaseManager*) */

void __thiscall
CMenuCampDataLoad_CMenuCampDataLoad(CMenuCampDataLoad *self,CMenuCampMain *param_1,CampDataBaseManager *param_2)

{
  undefined *puVar1;
  CMenuLoad *this_00;
  
  CMenuCampBase_CMenuCampBase((CMenuCampBase *)self,param_1,param_2);
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2190, 0, 8);
  *(undefined4 *)(((unsigned char *)self) + 8) = 0x1b;
  *(undefined **)self = puVar1 + 0x10;
                    /* try { // try from 00470900 to 00470917 has its CatchHandler @ 00470970 */
  CMenuBase_setNameMenu((CMenuBase *)self,"enMenuIDCamp_Data_Load");
  this_00 = (CMenuLoad *)(lift_new(0x390));
                    /* try { // try from 0047091c to 0047091f has its CatchHandler @ 00470960 */
  CMenuLoad_CMenuLoad(this_00);
  *(CMenuLoad **)(((unsigned char *)self) + 0x78) = this_00;
  *(undefined4 *)(((unsigned char *)this_00) + 0x54) = 0;
  if (*(float *)(((unsigned char *)this_00) + 0x50) == 1.0) {
    *(undefined4 *)(((unsigned char *)this_00) + 0x50) = 0x3f666666;
  }
  ((unsigned char *)this_00)[0x4c] = (unsigned char)0x1;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x4d) = 0x1;
  return;
}


static lift_fn_register lift_reg_CMenuCampDataLoad_CMenuCampDataLoad(0x3708d0UL, (void *)static_cast<void (*)(CMenuCampDataLoad *, CMenuCampMain *, CampDataBaseManager *)>(&CMenuCampDataLoad_CMenuCampDataLoad));
