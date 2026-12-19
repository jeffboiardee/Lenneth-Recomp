#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// createLookAt @ 0x8327cc

/* cocos2d_Mat4_createLookAt(float, float, float, float, float, float, float, float, float,
   cocos2d::Mat4*) */

void cocos2d_Mat4_createLookAt(float param_1,float param_2,float param_3,float param_4,float param_5,float param_6,
               float param_7,float param_8,float param_9,Mat4 *param_10)

{
  long lVar1;
  float fVar2;
  undefined4 local_b8;
  undefined4 local_b4;
  undefined4 local_b0;
  undefined4 local_a8;
  undefined4 local_a4;
  undefined4 local_a0;
  undefined4 local_98;
  undefined4 local_94;
  undefined4 local_90;
  alignas(8) unsigned char aVStack_88[0x10];
  alignas(8) unsigned char aVStack_78[0x10];
  alignas(8) unsigned char aVStack_68[0x10];
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  cocos2d_Vec3_Vec3((Vec3 *)aVStack_68,param_1,param_2,param_3);
                    /* try { // try from 00832814 to 00832827 has its CatchHandler @ 008329b8 */
  cocos2d_Vec3_Vec3((Vec3 *)aVStack_78,param_4,param_5,param_6);
                    /* try { // try from 0083282c to 0083283b has its CatchHandler @ 008329b0 */
  cocos2d_Vec3_Vec3((Vec3 *)aVStack_88,param_7,param_8,param_9);
                    /* try { // try from 0083283c to 00832843 has its CatchHandler @ 008329a8 */
  cocos2d_Vec3_normalize((Vec3 *)aVStack_88);
                    /* try { // try from 00832844 to 0083284b has its CatchHandler @ 008329a0 */
  cocos2d_Vec3_Vec3((Vec3 *)&local_98);
                    /* try { // try from 0083284c to 00832863 has its CatchHandler @ 008329c8 */
  cocos2d_Vec3_subtract((Vec3 *)aVStack_68,(Vec3 *)aVStack_78,(Vec3 *)&local_98);
  cocos2d_Vec3_normalize((Vec3 *)&local_98);
                    /* try { // try from 00832864 to 0083286b has its CatchHandler @ 00832998 */
  cocos2d_Vec3_Vec3((Vec3 *)&local_a8);
                    /* try { // try from 0083286c to 00832883 has its CatchHandler @ 008329c0 */
  cocos2d_Vec3_cross((Vec3 *)aVStack_88,(Vec3 *)&local_98,(Vec3 *)&local_a8);
  cocos2d_Vec3_normalize((Vec3 *)&local_a8);
                    /* try { // try from 00832884 to 0083288b has its CatchHandler @ 00832990 */
  cocos2d_Vec3_Vec3((Vec3 *)&local_b8);
                    /* try { // try from 0083288c to 0083291f has its CatchHandler @ 008329d0 */
  cocos2d_Vec3_cross((Vec3 *)&local_98,(Vec3 *)&local_a8,(Vec3 *)&local_b8);
  cocos2d_Vec3_normalize((Vec3 *)&local_b8);
  *(undefined4 *)param_10 = local_a8;
  *(undefined4 *)(((unsigned char *)param_10) + 4) = local_b8;
  *(undefined4 *)(((unsigned char *)param_10) + 8) = local_98;
  *(undefined4 *)(((unsigned char *)param_10) + 0xc) = 0;
  *(undefined4 *)(((unsigned char *)param_10) + 0x10) = local_a4;
  *(undefined4 *)(((unsigned char *)param_10) + 0x14) = local_b4;
  *(undefined4 *)(((unsigned char *)param_10) + 0x18) = local_94;
  *(undefined4 *)(((unsigned char *)param_10) + 0x1c) = 0;
  *(undefined4 *)(((unsigned char *)param_10) + 0x20) = local_a0;
  *(undefined4 *)(((unsigned char *)param_10) + 0x24) = local_b0;
  *(undefined4 *)(((unsigned char *)param_10) + 0x28) = local_90;
  *(undefined4 *)(((unsigned char *)param_10) + 0x2c) = 0;
  fVar2 = (float)cocos2d_Vec3_dot((Vec3 *)&local_a8,(Vec3 *)aVStack_68);
  *(float *)(((unsigned char *)param_10) + 0x30) = -fVar2;
  fVar2 = (float)cocos2d_Vec3_dot((Vec3 *)&local_b8,(Vec3 *)aVStack_68);
  *(float *)(((unsigned char *)param_10) + 0x34) = -fVar2;
  fVar2 = (float)cocos2d_Vec3_dot((Vec3 *)&local_98,(Vec3 *)aVStack_68);
  *(float *)(((unsigned char *)param_10) + 0x38) = -fVar2;
  *(undefined4 *)(((unsigned char *)param_10) + 0x3c) = 0x3f800000;
  cocos2d_Vec3_dtor((Vec3 *)&local_b8);
  cocos2d_Vec3_dtor((Vec3 *)&local_a8);
  cocos2d_Vec3_dtor((Vec3 *)&local_98);
  cocos2d_Vec3_dtor((Vec3 *)aVStack_88);
  cocos2d_Vec3_dtor((Vec3 *)aVStack_78);
  cocos2d_Vec3_dtor((Vec3 *)aVStack_68);
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_Mat4_createLookAt(0x7327ccUL, (void *)static_cast<void (*)(float, float, float, float, float, float, float, float, float, Mat4 *)>(&cocos2d_Mat4_createLookAt));
