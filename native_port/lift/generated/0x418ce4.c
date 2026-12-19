#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// bootpspScene @ 0x418ce4

/* WARNING: Type propagation algorithm not settling */
/* bootpspScene_bootpspScene() */

void __thiscall bootpspScene_bootpspScene(bootpspScene *self)

{
  undefined *puVar1;
  byte bVar2;
  long lVar3;
  int iVar4;
  void *extraout_x1;
  void *extraout_x1_00;
  void *extraout_x1_01;
  byte local_a0 [16];
  void *local_90;
  byte local_88 [16];
  void *local_78;
    alignas(8) unsigned char frame_70[0x18];
  byte local_58 [16];
  void *local_48;
  alignas(8) unsigned char local_40[24];
  void *local_30;
  long local_28;
  
  lVar3 = tpidr_el0;
  local_28 = *(long *)(lVar3 + 0x28);
  puVar1 = (*(unsigned char **)&PTR_vtable_00bc4f90) + 0x10;
  *(undefined4 *)(self + 0x10) = 0;
  *(undefined **)self = puVar1;
  *(unsigned char *)((char *)self + 0x14) = 0x0;
  puVar1 = (decltype(puVar1))lift_load(&PTR_singleton_00bc3448, 0, 8);
  if (((*(unsigned char *)lift_load(&PTR_singleton_00bc3448, 0, 8) & 1) == 0) &&
     (iVar4 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3448, 0, 8)), iVar4 != 0)) {
                    /* try { // try from 00418ef8 to 00418f03 has its CatchHandler @ 00418f78 */
    fine_lib_Lib_CPKManager_Lib_CPKManager((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8));
    __cxa_guard_release(lift_load(&PTR_singleton_00bc3448, 0, 8));
  }
                    /* try { // try from 00418d28 to 00418d37 has its CatchHandler @ 00419070 */
  lift_string_lift_string(((lift_string *)frame_70),"soundData.cpk");
                    /* try { // try from 00418d38 to 00418d43 has its CatchHandler @ 00419054 */
  fine_lib_Lib_FileManager_getOSConvertPath((Lib_FileManager *)((lift_string *)frame_70),extraout_x1);
                    /* try { // try from 00418d44 to 00418d4f has its CatchHandler @ 00419034 */
  cricocos2d_getResourcePath(local_40,local_58);
                    /* try { // try from 00418d50 to 00418d63 has its CatchHandler @ 00419014 */
  fine_lib_Lib_CPKManager_bindCPKFiles((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8),0,(void *)local_40);
  if (((byte)local_40[0] & 1) != 0) {
    lift_delete(local_30);
  }
  if ((local_58[0] & 1) != 0) {
    lift_delete(local_48);
  }
  if (((byte)((unsigned char *)frame_70)[0] & 1) == 0) {
    bVar2 = *puVar1;
  }
  else {
    lift_delete((*((void **)((char *)frame_70 + 0x10))));
    bVar2 = *puVar1;
  }
  if (((bVar2 & 1) == 0) && (iVar4 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3448, 0, 8)), iVar4 != 0)) {
                    /* try { // try from 00418f24 to 00418f2f has its CatchHandler @ 00418f74 */
    fine_lib_Lib_CPKManager_Lib_CPKManager((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8));
    __cxa_guard_release(lift_load(&PTR_singleton_00bc3448, 0, 8));
  }
                    /* try { // try from 00418db8 to 00418dc7 has its CatchHandler @ 00419010 */
  lift_string_lift_string(((lift_string *)frame_70),"movieData.cpk");
                    /* try { // try from 00418dc8 to 00418dd3 has its CatchHandler @ 00419000 */
  fine_lib_Lib_FileManager_getOSConvertPath((Lib_FileManager *)((lift_string *)frame_70),extraout_x1_00);
                    /* try { // try from 00418dd4 to 00418ddf has its CatchHandler @ 00418fec */
  cricocos2d_getResourcePath(local_40,local_88);
                    /* try { // try from 00418de0 to 00418df3 has its CatchHandler @ 00418fcc */
  fine_lib_Lib_CPKManager_bindCPKFiles((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8),1,(void *)local_40);
  if (((byte)local_40[0] & 1) != 0) {
    lift_delete(local_30);
  }
  if ((local_88[0] & 1) != 0) {
    lift_delete(local_78);
  }
  if (((byte)((unsigned char *)frame_70)[0] & 1) == 0) {
    bVar2 = *puVar1;
  }
  else {
    lift_delete((*((void **)((char *)frame_70 + 0x10))));
    bVar2 = *puVar1;
  }
  if (((bVar2 & 1) == 0) && (iVar4 = __cxa_guard_acquire(lift_load(&PTR_singleton_00bc3448, 0, 8)), iVar4 != 0)) {
                    /* try { // try from 00418f50 to 00418f5b has its CatchHandler @ 00418f70 */
    fine_lib_Lib_CPKManager_Lib_CPKManager((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8));
    __cxa_guard_release(lift_load(&PTR_singleton_00bc3448, 0, 8));
  }
                    /* try { // try from 00418e48 to 00418e57 has its CatchHandler @ 00418fc8 */
  lift_string_lift_string(((lift_string *)frame_70),"discData.cpk");
                    /* try { // try from 00418e58 to 00418e63 has its CatchHandler @ 00418fc4 */
  fine_lib_Lib_FileManager_getOSConvertPath((Lib_FileManager *)((lift_string *)frame_70),extraout_x1_01);
                    /* try { // try from 00418e64 to 00418e6f has its CatchHandler @ 00418fb0 */
  cricocos2d_getResourcePath(local_40,local_a0);
                    /* try { // try from 00418e70 to 00418e83 has its CatchHandler @ 00418f90 */
  fine_lib_Lib_CPKManager_bindCPKFiles((Lib_CPKManager *)lift_load(&PTR_singleton_00bc5978, 0, 8),2,(void *)local_40);
  if (((byte)local_40[0] & 1) != 0) {
    lift_delete(local_30);
  }
  if ((local_a0[0] & 1) != 0) {
    lift_delete(local_90);
  }
  if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_70 + 0x10))));
  }
  if (*(long *)(lVar3 + 0x28) != local_28) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_bootpspScene_bootpspScene(0x318ce4UL, (void *)static_cast<void (*)(bootpspScene *)>(&bootpspScene_bootpspScene));
