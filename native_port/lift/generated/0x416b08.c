#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// WldMapScene @ 0x416b08

/* WldMapScene_WldMapScene() */

void __thiscall WldMapScene_WldMapScene(WldMapScene *self)

{
  undefined *puVar1;
  CPSApp *this_00;
  FrameWallNode *this_01;
  CVPDataBase *this_02;
  
  *(undefined4 *)(((unsigned char *)self) + 0x10) = 0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_vtable_00bc2f80, 0, 8);
  *(undefined8 *)(((unsigned char *)self) + 0x38) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x20) = 0;
  *(undefined8 *)(((unsigned char *)self) + 0x28) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x30) = 0x0;
  *(undefined **)self = puVar1 + 0x10;
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_02 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_02 == (CVPDataBase *)0x0) {
                    /* try { // try from 00416b4c to 00416b53 has its CatchHandler @ 00416bc8 */
    this_02 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00416b58 to 00416b5b has its CatchHandler @ 00416bb0 */
    CVPDataBase_CVPDataBase(this_02);
    *(CVPDataBase **)puVar1 = this_02;
  }
                    /* try { // try from 00416b60 to 00416b73 has its CatchHandler @ 00416bc8 */
  CVPDataBase_setSkipFieldFadeIn(this_02,false);
  this_00 = (CPSApp *)(lift_new(0x10));
  *(undefined8 *)this_00 = 0;
  *(undefined8 *)(((unsigned char *)this_00) + 8) = 0;
                    /* try { // try from 00416b7c to 00416b7f has its CatchHandler @ 00416bb4 */
  CPSApp_CPSApp(this_00);
  *(undefined **)this_00 = (*(unsigned char **)&PTR_vtable_00bc3500) + 0x10;
  *(CPSApp **)(((unsigned char *)self) + 0x18) = this_00;
                    /* try { // try from 00416b94 to 00416b9f has its CatchHandler @ 00416bc8 */
  this_01 = (FrameWallNode *)FrameWallNode_getInstance();
  FrameWallNode_setMapName(this_01,0x800);
  return;
}


static lift_fn_register lift_reg_WldMapScene_WldMapScene(0x316b08UL, (void *)static_cast<void (*)(WldMapScene *)>(&WldMapScene_WldMapScene));
