#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addTexture @ 0x40b158

/* ss_CellCache_addTexture(lift_string const&, lift_string const&, ss::SsTexWrapMode::_enum,
   ss::SsTexFilterMode::_enum) */

void __thiscall
ss_CellCache_addTexture(CellCache *self,
          lift_string *param_1,
          void *param_2,uint param_4,int param_5)

{
  void *pvVar1;
  undefined8 *puVar2;
  ulong *puVar3;
  lift_string *pbVar4;
  char cVar5;
  long lVar6;
  long *plVar7;
  ulong uVar8;
  Director *this_00;
  TextureCache *this_01;
  Texture2D *this_02;
  void *pbVar9;
  undefined4 uVar10;
  void *__dest;
  byte local_a0;
  void *local_90;
  // local_88 and local_80 are the two halves of the 16-byte _TexParams passed to setTexParameters.
  undefined8 tex_params_pair[2];
  undefined8 &local_88 = tex_params_pair[0];
  undefined8 &local_80 = tex_params_pair[1];
  Texture2D *local_78;
    alignas(8) unsigned char frame_70[0x18];
  long local_58;
  
  lVar6 = tpidr_el0;
  local_58 = *(long *)(lVar6 + 0x28);
  pbVar9 = (void *)(param_2);
  lift_string_lift_string(((lift_string *)((char *)frame_70 + 0x0)),"");
                    /* try { // try from 0040b1a4 to 0040b20b has its CatchHandler @ 0040b450 */
  plVar7 = (long *)cocos2d_FileUtils_getInstance();
  uVar8 = lift_icall((void *)(*plVar7 + 0x100), plVar7,param_1);
  if ((uVar8 & 1) == 0) {
    uVar8 = *(ulong *)((char *)param_2 + 8);
    pbVar9 = (void *)(*(void **)((char *)param_2 + 0x10));
    if (((byte)*(byte *)param_2 & 1) == 0) {
      pbVar9 = (void *)((char *)param_2 + 1);
      uVar8 = (ulong)((byte)*(byte *)param_2 >> 1);
    }
    lift_string_append(((lift_string *)((char *)frame_70 + 0x0)),(char *)pbVar9,uVar8);
    uVar8 = (ulong)((byte)((unsigned char *)frame_70)[0x0] >> 1);
    if (((byte)((unsigned char *)frame_70)[0x0] & 1) != 0) {
      uVar8 = (*((ulong *)((char *)frame_70 + 0x8)));
    }
    if (uVar8 != 0) {
      pvVar1 = (void *)((ulong)((lift_string *)((char *)frame_70 + 0x0)) | 1);
      if (((byte)((unsigned char *)frame_70)[0x0] & 1) != 0) {
        pvVar1 = (*((void **)((char *)frame_70 + 0x10)));
      }
      cVar5 = *(char *)((long)pvVar1 + (uVar8 - 1));
      if ((cVar5 != '/') && (cVar5 != '\\')) {
                    /* try { // try from 0040b250 to 0040b283 has its CatchHandler @ 0040b440 */
        lift_string_append(((lift_string *)((char *)frame_70 + 0x0)),"/",1);
      }
    }
    pbVar9 = (void *)(*(void **)(((unsigned char *)param_1) + 8));
    pbVar4 = *(lift_string **)
              (((unsigned char *)param_1) + 0x10);
    if (((byte)*(byte *)param_1 & 1) == 0) {
      pbVar4 = (lift_string *)(((unsigned char *)param_1) + 1);
      pbVar9 = (void *)(ulong)((byte)*(byte *)param_1 >> 1);
    }
    lift_string_append(((lift_string *)((char *)frame_70 + 0x0)),(char *)pbVar4,(ulong)pbVar9);
  }
  else if (((lift_string *)((char *)frame_70 + 0x0)) != param_1) {
    pbVar9 = (void *)(*(void **)(((unsigned char *)param_1) + 8));
    pbVar4 = *(lift_string **)
              (((unsigned char *)param_1) + 0x10);
    if (((byte)*(byte *)param_1 & 1) == 0) {
      pbVar4 = (lift_string *)(((unsigned char *)param_1) + 1);
      pbVar9 = (void *)(ulong)((byte)*(byte *)param_1 >> 1);
    }
    lift_string_assign(((lift_string *)((char *)frame_70 + 0x0)),(char *)pbVar4,(ulong)pbVar9);
  }
                    /* try { // try from 0040b284 to 0040b28b has its CatchHandler @ 0040b44c */
  this_00 = (Director *)cocos2d_Director_getInstance();
  this_01 = (TextureCache *)cocos2d_Director_getTextureCache(this_00);
                    /* try { // try from 0040b28c to 0040b293 has its CatchHandler @ 0040b444 */
  this_02 = (Texture2D *)cocos2d_TextureCache_addImage(this_01,(void *)((lift_string *)((char *)frame_70 + 0x0)));
  local_80 = 0;
  local_88 = 0;
  if (param_4 < 3) {
    local_80 = CONCAT44(*(undefined4 *)(&DAT_009ca344 + (long)(int)param_4 * 4),
                        *(undefined4 *)(&DAT_009ca344 + (long)(int)param_4 * 4));
  }
  if (param_5 == 0) {
    uVar10 = 0x2600;
LAB_0040b2d0:
    local_88 = CONCAT44(uVar10,uVar10);
  }
  else if (param_5 == 1) {
    uVar10 = 0x2601;
    goto LAB_0040b2d0;
  }
                    /* try { // try from 0040b2d4 to 0040b2df has its CatchHandler @ 0040b448 */
  local_78 = (Texture2D *)(this_02);
  cocos2d_Texture2D_setTexParameters(this_02,(_TexParams *)&local_88);
                    /* try { // try from 0040b2e4 to 0040b2f7 has its CatchHandler @ 0040b43c */
  if ((this_02 == (Texture2D *)0x0) &&
     (lift_string_concat_cstr(((lift_string *)((char *)frame_70 + 0x0)), "Can\'t load image > ", pbVar9),
     (local_a0 & 1) != 0)) {
    lift_delete(local_90);
  }
  puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x20));
  if (puVar2 == *(undefined8 **)(((unsigned char *)self) + 0x28)) {
                    /* try { // try from 0040b328 to 0040b36b has its CatchHandler @ 0040b448 */
    lift_vector_push_back<cocos2d::Texture2D*>((void *)
               (((unsigned char *)self) + 0x18),&local_78);
  }
  else {
    *puVar2 = (undefined8)(local_78);
    *(undefined8 **)(((unsigned char *)self) + 0x20) = puVar2 + 1;
  }
  pvVar1 = (*((void **)((char *)frame_70 + 0x10)));
  puVar3 = (ulong *)(*(ulong **)(((unsigned char *)self) + 8));
  if (puVar3 == *(ulong **)(((unsigned char *)self) + 0x10)) {
    lift_vector_push_back<lift_string>((void
                *)self,(void *)((lift_string *)((char *)frame_70 + 0x0)));
    goto joined_r0x0040b370;
  }
  *puVar3 = 0;
  puVar3[1] = 0;
  puVar3[2] = 0;
  if (((byte)((unsigned char *)frame_70)[0x0] & 1) == 0) {
    puVar3[2] = (ulong)(*((void **)((char *)frame_70 + 0x10)));
    puVar3[1] = (*((ulong *)((char *)frame_70 + 0x8)));
    *puVar3 = lift_load(((lift_string *)((char *)frame_70 + 0x0)), 0, 8);
  }
  else {
    if (0xffffffffffffffef < (*((ulong *)((char *)frame_70 + 0x8)))) {
                    /* try { // try from 0040b420 to 0040b427 has its CatchHandler @ 0040b428 */
                    /* WARNING: Subroutine does not return */
      lift_unreachable();
    }
    if ((*((ulong *)((char *)frame_70 + 0x8))) < 0x17) {
      __dest = (void *)((long)puVar3 + 1);
      *(char *)puVar3 = (char)((int)(*((ulong *)((char *)frame_70 + 0x8))) << 1);
      if ((*((ulong *)((char *)frame_70 + 0x8))) != 0) goto LAB_0040b3f4;
    }
    else {
      uVar8 = (*((ulong *)((char *)frame_70 + 0x8))) + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 0040b3dc to 0040b3e3 has its CatchHandler @ 0040b428 */
      __dest = (decltype(__dest))lift_new(uVar8);
      puVar3[1] = (*((ulong *)((char *)frame_70 + 0x8)));
      puVar3[2] = (ulong)__dest;
      *puVar3 = uVar8 | 1;
LAB_0040b3f4:
      memcpy(__dest,pvVar1,(*((ulong *)((char *)frame_70 + 0x8))));
    }
    *(undefined1 *)((long)__dest + (*((ulong *)((char *)frame_70 + 0x8)))) = 0;
  }
  *(ulong **)(((unsigned char *)self) + 8) = puVar3 + 3;
joined_r0x0040b370:
  if (((byte)((unsigned char *)frame_70)[0x0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_70 + 0x10))));
  }
  if (*(long *)(lVar6 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_CellCache_addTexture(0x30b158UL, (void *)static_cast<void (*)(CellCache *, lift_string *, void *, uint, int)>(&ss_CellCache_addTexture));
