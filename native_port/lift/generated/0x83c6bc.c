#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setProjection @ 0x83c6bc

/* cocos2d_Director_setProjection(cocos2d::Director::Projection) */

void __thiscall cocos2d_Director_setProjection__0x83c6bc(Director *self,int param_2)

{
  undefined8 *puVar1;
  long lVar2;
  undefined *puVar3;
  ulong uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  float fVar12;
  alignas(8) unsigned char aVStack_150[0x10];
  alignas(8) unsigned char aVStack_140[0x10];
  alignas(8) unsigned char aVStack_130[0x10];
  float local_120;
  float local_11c;
  undefined8 local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  alignas(8) unsigned char aMStack_d8[0x40];
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  cocos2d_Size_Size((Size *)&local_120,(Size *)(((unsigned char *)self) + 0x180));
  if ((local_120 == 0.0) || (local_11c == 0.0)) goto LAB_0083c960;
  if (*(long **)(((unsigned char *)self) + 0xf0) != (long *)0x0) {
    lift_icall((void *)(**(long **)(((unsigned char *)self) + 0xf0) + 0xb8), *(long **)(((unsigned char *)self) + 0xf0), 0,0,*(undefined4 *)(((unsigned char *)self) + 0x180),*(undefined4 *)(((unsigned char *)self) + 0x184));
  }
  if (param_2 == 1) {
    fVar12 = *(float *)(((unsigned char *)self) + 0x184);
    cocos2d_Mat4_Mat4((Mat4 *)&local_98);
                    /* try { // try from 0083c7f4 to 0083c7fb has its CatchHandler @ 0083c9ec */
    cocos2d_Mat4_Mat4((Mat4 *)aMStack_d8);
                    /* try { // try from 0083c820 to 0083c833 has its CatchHandler @ 0083c9e4 */
    cocos2d_Mat4_createPerspective(60.0,local_120 / local_11c,10.0,fVar12 / 1.1566 + local_11c * 0.5,(Mat4 *)&local_98);
                    /* try { // try from 0083c840 to 0083c84b has its CatchHandler @ 0083c9dc */
    cocos2d_Vec3_Vec3((Vec3 *)aVStack_130,local_120 * 0.5,local_11c * 0.5,fVar12 / 1.1566);
                    /* try { // try from 0083c858 to 0083c863 has its CatchHandler @ 0083c9d4 */
    cocos2d_Vec3_Vec3((Vec3 *)aVStack_140,local_120 * 0.5,local_11c * 0.5,0.0);
                    /* try { // try from 0083c864 to 0083c877 has its CatchHandler @ 0083c9b4 */
    cocos2d_Vec3_Vec3((Vec3 *)aVStack_150,0.0,1.0,0.0);
                    /* try { // try from 0083c878 to 0083c88b has its CatchHandler @ 0083c9a4 */
    cocos2d_Mat4_createLookAt((Vec3 *)aVStack_130,(Vec3 *)aVStack_140,(Vec3 *)aVStack_150,(Mat4 *)aMStack_d8);
                    /* try { // try from 0083c88c to 0083c897 has its CatchHandler @ 0083c9a0 */
    cocos2d_Mat4_Mat4((Mat4 *)&local_118,(Mat4 *)&local_98);
                    /* try { // try from 0083c898 to 0083c8a3 has its CatchHandler @ 0083c990 */
    cocos2d_Mat4_multiply((Mat4 *)&local_118,(Mat4 *)aMStack_d8);
    uVar4 = (*(long *)(((unsigned char *)self) + 0x68) + *(long *)(((unsigned char *)self) + 0x60)) - 1;
    puVar1 = (undefined8 *)
             (*(long *)(*(long *)(((unsigned char *)self) + 0x48) + (uVar4 >> 3 & 0x1ffffffffffffff8)) +
             (uVar4 & 0x3f) * 0x40);
    puVar1[5] = (undefined8)(uStack_f0);
    puVar1[4] = (undefined8)(local_f8);
    puVar1[7] = (undefined8)(uStack_e0);
    puVar1[6] = (undefined8)(local_e8);
    puVar1[1] = (undefined8)(uStack_110);
    *puVar1 = (undefined8)(local_118);
    puVar1[3] = (undefined8)(uStack_100);
    puVar1[2] = (undefined8)(local_108);
    uVar4 = (*(long *)(((unsigned char *)self) + 0x38) + *(long *)(((unsigned char *)self) + 0x30)) - 1;
    puVar1 = (undefined8 *)
             (*(long *)(*(long *)(((unsigned char *)self) + 0x18) + (uVar4 >> 3 & 0x1ffffffffffffff8)) +
             (uVar4 & 0x3f) * 0x40);
    uVar5 = *(undefined8 *)lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
    uVar7 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x18);
    uVar6 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x10);
    uVar9 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x28);
    uVar8 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x20);
    uVar11 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x38);
    uVar10 = *(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 0x30);
    puVar1[1] = (undefined8)(*(undefined8 *)((*(unsigned char **)&PTR_IDENTITY_00bc2df0) + 8));
    *puVar1 = (undefined8)(uVar5);
    puVar1[3] = (undefined8)(uVar7);
    puVar1[2] = (undefined8)(uVar6);
    puVar1[5] = (undefined8)(uVar9);
    puVar1[4] = (undefined8)(uVar8);
    puVar1[7] = (undefined8)(uVar11);
    puVar1[6] = (undefined8)(uVar10);
    cocos2d_Mat4_dtor((Mat4 *)&local_118);
    cocos2d_Vec3_dtor((Vec3 *)aVStack_150);
    cocos2d_Vec3_dtor((Vec3 *)aVStack_140);
    cocos2d_Vec3_dtor((Vec3 *)aVStack_130);
    cocos2d_Mat4_dtor((Mat4 *)aMStack_d8);
LAB_0083c948:
    cocos2d_Mat4_dtor((Mat4 *)&local_98);
  }
  else if (param_2 == 0) {
    cocos2d_Mat4_Mat4((Mat4 *)&local_98);
                    /* try { // try from 0083c74c to 0083c76b has its CatchHandler @ 0083c9f0 */
    cocos2d_Mat4_createOrthographicOffCenter(0.0,local_120,0.0,local_11c,-1024.0,1024.0,(Mat4 *)&local_98);
    puVar3 = (decltype(puVar3))lift_load(&PTR_IDENTITY_00bc2df0, 0, 8);
    uVar4 = (*(long *)(((unsigned char *)self) + 0x68) + *(long *)(((unsigned char *)self) + 0x60)) - 1;
    puVar1 = (undefined8 *)
             (*(long *)(*(long *)(((unsigned char *)self) + 0x48) + (uVar4 >> 3 & 0x1ffffffffffffff8)) +
             (uVar4 & 0x3f) * 0x40);
    puVar1[1] = (undefined8)(uStack_90);
    *puVar1 = (undefined8)(local_98);
    puVar1[3] = (undefined8)(uStack_80);
    puVar1[2] = (undefined8)(uStack_88);
    puVar1[5] = (undefined8)(uStack_70);
    puVar1[4] = (undefined8)(local_78);
    puVar1[7] = (undefined8)(uStack_60);
    puVar1[6] = (undefined8)(uStack_68);
    uVar6 = *(undefined8 *)(puVar3 + 8);
    uVar5 = *(undefined8 *)puVar3;
    uVar8 = *(undefined8 *)(puVar3 + 0x18);
    uVar7 = *(undefined8 *)(puVar3 + 0x10);
    uVar9 = *(undefined8 *)(puVar3 + 0x20);
    uVar11 = *(undefined8 *)(puVar3 + 0x38);
    uVar10 = *(undefined8 *)(puVar3 + 0x30);
    uVar4 = (*(long *)(((unsigned char *)self) + 0x38) + *(long *)(((unsigned char *)self) + 0x30)) - 1;
    puVar1 = (undefined8 *)
             (*(long *)(*(long *)(((unsigned char *)self) + 0x18) + (uVar4 >> 3 & 0x1ffffffffffffff8)) +
             (uVar4 & 0x3f) * 0x40);
    puVar1[5] = (undefined8)(*(undefined8 *)(puVar3 + 0x28));
    puVar1[4] = (undefined8)(uVar9);
    puVar1[7] = (undefined8)(uVar11);
    puVar1[6] = (undefined8)(uVar10);
    puVar1[1] = (undefined8)(uVar6);
    *puVar1 = (undefined8)(uVar5);
    puVar1[3] = (undefined8)(uVar8);
    puVar1[2] = (undefined8)(uVar7);
    goto LAB_0083c948;
  }
  *(int *)(((unsigned char *)self) + 0x17c) = param_2;
  cocos2d_GL_setProjectionMatrixDirty();
  cocos2d_EventDispatcher_dispatchEvent(*(EventDispatcher **)(((unsigned char *)self) + 0xb0),*(Event **)(((unsigned char *)self) + 0xb8));
LAB_0083c960:
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}
