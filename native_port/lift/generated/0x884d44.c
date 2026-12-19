#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithString @ 0x884d44

/* cocos2d_Texture2D_initWithString(char const*, cocos2d::FontDefinition const&) */

uint __thiscall
cocos2d_Texture2D_initWithString(Texture2D *self,char *param_1,FontDefinition *param_2)

{
  long lVar1;
  undefined4 uVar2;
  uint uVar3;
  size_t sVar4;
  long lVar5;
  ulong uVar6;
  void *pvVar7;
  void *pvVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  float fVar12;
  long local_f8;
  void *pvStack_f0;
  alignas(8) unsigned char aSStack_e8[0x8];
  Device aDStack_e0 [20];
  alignas(8) unsigned char local_cc[0x8];
    alignas(8) unsigned char frame_c8[0x18];
  undefined8 local_b0;
  undefined4 local_a8;
  undefined8 local_a4;
  undefined4 local_9c;
  unsigned char local_98;
  alignas(8) unsigned char aSStack_94[0x8];
  undefined8 local_8c;
  undefined8 local_84;
  undefined8 uStack_7c;
  undefined4 local_74;
  int local_70;
  int iStack_6c;
  void *local_68;
  int local_60;
  long local_58;
  
  lVar1 = tpidr_el0;
  local_58 = *(long *)(lVar1 + 0x28);
  if ((param_1 == (char *)0x0) || (sVar4 = strlen(param_1), sVar4 == 0)) {
LAB_00884dc0:
    uVar3 = 0;
  }
  else {
    cocos2d_VolatileTextureMgr_addStringTexture(self,param_1,param_2);
    uVar3 = (decltype(uVar3))lift_load(&DAT_00d8a148, 0, 8);
    iVar10 = *(int *)(((unsigned char *)param_2) + 0x20);
    if (iVar10 == 2) {
      iVar9 = *(int *)(((unsigned char *)param_2) + 0x1c);
      iVar10 = 0x21;
      iVar11 = 0x23;
    }
    else if (iVar10 == 1) {
      iVar9 = *(int *)(((unsigned char *)param_2) + 0x1c);
      iVar10 = 0x31;
      iVar11 = 0x33;
    }
    else {
      if (iVar10 != 0) goto LAB_00884dc0;
      iVar9 = *(int *)(((unsigned char *)param_2) + 0x1c);
      iVar10 = 0x11;
      iVar11 = 0x13;
    }
    if (iVar9 != 0) {
      iVar10 = iVar10 + 1;
    }
    if (iVar9 != 1) {
      iVar11 = iVar10;
    }
    local_f8 = 0;
    pvStack_f0 = (void *)0x0;
    lift_string_basic_string(((lift_string *)frame_c8),(void *)param_2);
    local_a8 = *(undefined4 *)(((unsigned char *)param_2) + 0x20);
    local_b0 = *(undefined8 *)(((unsigned char *)param_2) + 0x18);
                    /* try { // try from 00884e54 to 00884e73 has its CatchHandler @ 00885008 */
    cocos2d_Size_Size((Size *)&local_a4,(Size *)(((unsigned char *)param_2) + 0x24));
    local_9c = *(undefined4 *)(((unsigned char *)param_2) + 0x2c);
    local_98 = ((unsigned char *)param_2)[0x30];
    cocos2d_Size_Size((Size *)aSStack_94,(Size *)(((unsigned char *)param_2) + 0x34));
    local_8c = *(undefined8 *)(((unsigned char *)param_2) + 0x3c);
    local_74 = *(undefined4 *)(((unsigned char *)param_2) + 0x54);
    uStack_7c = *(undefined8 *)(((unsigned char *)param_2) + 0x4c);
    local_84 = *(undefined8 *)(((unsigned char *)param_2) + 0x44);
                    /* try { // try from 00884e8c to 00884e8f has its CatchHandler @ 00884fd4 */
    lVar5 = (decltype(lVar5))cocos2d_Director_getInstance();
    fVar12 = *(float *)(lVar5 + 0x188);
    local_98 = (unsigned char)0x0;
    local_a4 = CONCAT44(lift_f32hi((uint64_t)(local_a4)) * fVar12,lift_f32lo((uint64_t)(local_a4)) * fVar12);
    uStack_7c = CONCAT44((*(uint32_t *)((char *)&uStack_7c + 4)),fVar12 * lift_f32lo((uint64_t)(uStack_7c)));
    local_b0 = CONCAT44((*(uint32_t *)((char *)&local_b0 + 4)),(int)(fVar12 * (float)(int)local_b0));
                    /* try { // try from 00884ec4 to 00884ee3 has its CatchHandler @ 00884fc4 */
    cocos2d_Device_getTextureDataForText(aDStack_e0,param_1,((lift_string *)frame_c8),iVar11,&iStack_6c,&local_70,local_cc);
                    /* try { // try from 00884ee4 to 00884eeb has its CatchHandler @ 00884fc0 */
    uVar6 = (decltype(uVar6))cocos2d_Data_isNull((Data *)aDStack_e0);
    if ((uVar6 & 1) == 0) {
                    /* try { // try from 00884f04 to 00884f87 has its CatchHandler @ 00884fe4 */
      cocos2d_Size_Size((Size *)aSStack_e8,(float)iStack_6c,(float)local_70);
      pvVar7 = (void *)cocos2d_Data_getBytes((Data *)aDStack_e0);
      local_60 = iStack_6c * local_70 * 4;
      if ((uVar3 | 2) == 2) {
        uVar2 = 2;
        local_f8 = (long)local_60;
        pvStack_f0 = pvVar7;
      }
      else {
        uVar2 = (decltype(uVar2))cocos2d_Texture2D_convertRGBA8888ToFormat(pvVar7,(long)local_60,uVar3,&pvStack_f0,&local_f8);
        local_60 = (int)local_f8;
      }
      pvVar7 = pvStack_f0;
      local_68 = pvStack_f0;
      uVar3 = (decltype(uVar3))cocos2d_Texture2D_initWithMipmaps(self,&local_68,1,uVar2,iStack_6c,local_70);
      if ((pvVar7 != (void *)0x0) &&
         (pvVar8 = (void *)cocos2d_Data_getBytes((Data *)aDStack_e0), pvVar7 != pvVar8)) {
        free(pvVar7);
      }
      ((unsigned char *)self)[0x2c] = local_cc[0];
    }
    else {
      uVar3 = 0;
    }
    cocos2d_Data_dtor((Data *)aDStack_e0);
    if (((byte)((unsigned char *)frame_c8)[0] & 1) != 0) {
      lift_delete((*((void **)((char *)frame_c8 + 0x10))));
    }
  }
  if (*(long *)(lVar1 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar3 & 1;
}


static lift_fn_register lift_reg_cocos2d_Texture2D_initWithString(0x784d44UL, (void *)static_cast<uint (*)(Texture2D *, char *, FontDefinition *)>(&cocos2d_Texture2D_initWithString));
