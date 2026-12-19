#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// setUniformsForBuiltins @ 0x86c41c

/* cocos2d_GLProgram_setUniformsForBuiltins(cocos2d::Mat4 const&) */

void __thiscall cocos2d_GLProgram_setUniformsForBuiltins__0x86c41c(GLProgram *self,Mat4 *param_1)

{
  int iVar1;
  alignas(8) unsigned char GVar2[0xd8];
  long lVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  Mat4 *pMVar8;
  ulong uVar9;
  float fVar10;
  float fVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  undefined1 local_d0 [8];
  float local_c8;
  undefined8 local_c4;
  undefined4 local_bc;
  undefined8 local_b8;
  undefined4 local_b0;
  float local_a8;
  float fStack_a4;
  float local_a0;
  float fStack_9c;
  undefined8 local_98;
  undefined4 local_90;
  undefined8 local_88;
  undefined4 local_80;
  undefined8 local_78;
  undefined4 local_70;
  long local_68;
  
  lVar3 = tpidr_el0;
  local_68 = *(long *)(lVar3 + 0x28);
  pMVar8 = (Mat4 *)cocos2d_Director_getMatrix(*(Director **)(((unsigned char *)self) + 200),1);
  if ((((unsigned char *)self)[0xd0] >> 4 & 1) != 0) {
    iVar1 = *(int *)(((unsigned char *)self) + 0x1c);
    uVar9 = (decltype(uVar9))cocos2d_GLProgram_updateUniformLocation(self,iVar1,pMVar8,0x40);
    if ((uVar9 & 1) != 0) {
      glUniformMatrix4fv(iVar1,1,0,pMVar8);
    }
  }
  if ((((unsigned char *)self)[0xd0] >> 3 & 1) != 0) {
    iVar1 = *(int *)(((unsigned char *)self) + 0x20);
    uVar9 = (decltype(uVar9))cocos2d_GLProgram_updateUniformLocation(self,iVar1,param_1,0x40);
    if ((uVar9 & 1) != 0) {
      glUniformMatrix4fv(iVar1,1,0,param_1);
    }
  }
  lift_store(&GVar2, (uint64_t)(((unsigned char *)self)[0xd0]));
  if (((byte)lift_load(&GVar2, 0, 1) >> 2 & 1) != 0) {
    cocos2d_Mat4_Mat4((Mat4 *)&local_a8,pMVar8);
                    /* try { // try from 0086c4e8 to 0086c4f3 has its CatchHandler @ 0086c788 */
    cocos2d_Mat4_multiply((Mat4 *)&local_a8,param_1);
    iVar1 = *(int *)(((unsigned char *)self) + 0x24);
                    /* try { // try from 0086c4f8 to 0086c523 has its CatchHandler @ 0086c790 */
    uVar9 = (decltype(uVar9))cocos2d_GLProgram_updateUniformLocation(self,iVar1,&local_a8,0x40);
    if ((uVar9 & 1) != 0) {
      glUniformMatrix4fv(iVar1,1,0,&local_a8);
    }
    cocos2d_Mat4_dtor((Mat4 *)&local_a8);
    lift_store(&GVar2, (uint64_t)(((unsigned char *)self)[0xd0]));
  }
  if (((byte)lift_load(&GVar2, 0, 1) >> 1 & 1) != 0) {
    cocos2d_Mat4_Mat4((Mat4 *)&local_a8,param_1);
    local_70 = 0;
    local_78 = 0;
                    /* try { // try from 0086c548 to 0086c557 has its CatchHandler @ 0086c794 */
    cocos2d_Mat4_inverse((Mat4 *)&local_a8);
    cocos2d_Mat4_transpose((Mat4 *)&local_a8);
    local_c8 = local_a0;
    local_c4 = local_98;
    local_bc = local_90;
    local_b8 = local_88;
    local_b0 = local_80;
    iVar1 = *(int *)(((unsigned char *)self) + 0x28);
                    /* try { // try from 0086c58c to 0086c5b7 has its CatchHandler @ 0086c78c */
    uVar9 = (decltype(uVar9))cocos2d_GLProgram_updateUniformLocation(self,iVar1,local_d0,0x24);
    if ((uVar9 & 1) != 0) {
      glUniformMatrix3fv(iVar1,1,0,local_d0);
    }
    cocos2d_Mat4_dtor((Mat4 *)&local_a8);
    lift_store(&GVar2, (uint64_t)(((unsigned char *)self)[0xd0]));
  }
  if (((byte)lift_load(&GVar2, 0, 1) & 1) != 0) {
    iVar1 = *(int *)(((unsigned char *)self) + 0x2c);
    fVar10 = (float)NEON_ucvtf(*(undefined4 *)(*(long *)(((unsigned char *)self) + 200) + 0x134));
    fVar10 = *(float *)(*(long *)(((unsigned char *)self) + 200) + 0x100) * fVar10;
    local_a8 = fVar10 / 10.0;
    fStack_a4 = fVar10;
    local_a0 = fVar10 + fVar10;
    fStack_9c = fVar10 * 4.0;
    uVar9 = (decltype(uVar9))cocos2d_GLProgram_updateUniformLocation(self,iVar1,&local_a8,0x10);
    if ((uVar9 & 1) != 0) {
      glUniform4f(fVar10 / 10.0,fVar10,fVar10 + fVar10,fVar10 * 4.0,iVar1);
    }
    iVar1 = *(int *)(((unsigned char *)self) + 0x30);
    fVar13 = fVar10 * 0.125;
    fVar14 = fVar10 * 0.5;
    fVar12 = fVar10 * 0.25;
    fVar11 = sinf(fVar10);
    local_a8 = fVar13;
    fStack_a4 = fVar12;
    local_a0 = fVar14;
    fStack_9c = fVar11;
    uVar9 = (decltype(uVar9))cocos2d_GLProgram_updateUniformLocation(self,iVar1,&local_a8,0x10);
    if ((uVar9 & 1) != 0) {
      glUniform4f(fVar13,fVar12,fVar14,fVar11,iVar1);
    }
    iVar1 = *(int *)(((unsigned char *)self) + 0x34);
    fVar10 = cosf(fVar10);
    local_a8 = fVar13;
    fStack_a4 = fVar12;
    local_a0 = fVar14;
    fStack_9c = fVar10;
    uVar9 = (decltype(uVar9))cocos2d_GLProgram_updateUniformLocation(self,iVar1,&local_a8,0x10);
    if ((uVar9 & 1) != 0) {
      glUniform4f(fVar13,fVar12,fVar14,fVar10,iVar1);
    }
    lift_store(&GVar2, (uint64_t)(((unsigned char *)self)[0xd0]));
  }
  if (((byte)lift_load(&GVar2, 0, 1) >> 5 & 1) != 0) {
    iVar1 = *(int *)(((unsigned char *)self) + 0x38);
    iVar4 = rand();
    iVar5 = rand();
    iVar6 = rand();
    iVar7 = rand();
    local_a8 = (float)iVar4 * 4.656613e-10;
    fStack_a4 = (float)iVar5 * 4.656613e-10;
    local_a0 = (float)iVar6 * 4.656613e-10;
    fStack_9c = (float)iVar7 * 4.656613e-10;
    uVar9 = (decltype(uVar9))cocos2d_GLProgram_updateUniformLocation(self,iVar1,&local_a8,0x10);
    if ((uVar9 & 1) != 0) {
      glUniform4f((float)iVar4 * 4.656613e-10,(float)iVar5 * 4.656613e-10,
                  (float)iVar6 * 4.656613e-10,(float)iVar7 * 4.656613e-10,iVar1);
    }
  }
  if (*(long *)(lVar3 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_cocos2d_GLProgram_setUniformsForBuiltins(0x76c41cUL, (void *)static_cast<void (*)(GLProgram *, Mat4 *)>(&cocos2d_GLProgram_setUniformsForBuiltins__0x86c41c));
