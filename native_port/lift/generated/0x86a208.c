#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// initWithByteArrays @ 0x86a208

/* cocos2d_GLProgram_initWithByteArrays(char const*, char const*, lift_string const&) */

undefined8 __thiscall
cocos2d_GLProgram_initWithByteArrays(GLProgram *self,char *param_1,char *param_2,void *param_3)

{
  ulong uVar1;
  long lVar2;
  char *pcVar3;
  undefined8 *puVar4;
  undefined4 uVar5;
  GLProgram *this_00;
  GLProgram *extraout_x0;
  GLProgram *extraout_x0_00;
  long lVar6;
  long lVar7;
  ulong uVar8;
  undefined8 uVar9;
  void *pvVar10;
  GLProgram *pGVar11;
  GLProgram *pGVar12;
  char *pcVar13;
    alignas(8) unsigned char frame_b8[0x18];
  byte local_a0 [8];
  ulong local_98;
  char *local_90;
    alignas(8) unsigned char frame_88[0x18];
    alignas(8) unsigned char frame_70[0x18];
  long local_58;
  
  lVar2 = tpidr_el0;
  local_58 = *(long *)(lVar2 + 0x28);
  uVar5 = (decltype(uVar5))glCreateProgram();
  *(undefined4 *)(((unsigned char *)self) + 0xc) = uVar5;
  this_00 = (GLProgram *)
            lift_string_lift_string(((lift_string *)frame_b8),"");
  uVar8 = (ulong)((byte)*(byte *)param_3 >> 1);
  if (((byte)*(byte *)param_3 & 1) != 0) {
    uVar8 = *(ulong *)((char *)param_3 + 8);
  }
  if (uVar8 != 0) {
                    /* try { // try from 0086a270 to 0086a27f has its CatchHandler @ 0086a4ec */
    lift_string_basic_string(((lift_string *)frame_70),param_3);
    uVar8 = (ulong)((byte)((unsigned char *)frame_70)[0] >> 1);
    pcVar13 = (char *)((ulong)((lift_string *)frame_70) | 1);
    uVar1 = uVar8;
    if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
      pcVar13 = (*((char **)((char *)frame_70 + 0x10)));
      uVar1 = (*((ulong *)((char *)frame_70 + 0x8)));
    }
    if (pcVar13[uVar1 - 1] != ';') {
                    /* try { // try from 0086a2b4 to 0086a2c3 has its CatchHandler @ 0086a4d8 */
      lift_string_append(((lift_string *)frame_70),1,';');
      uVar8 = (ulong)((byte)((unsigned char *)frame_70)[0] >> 1);
    }
    pcVar13 = (char *)((ulong)((lift_string *)frame_70) | 1);
    if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
      pcVar13 = (*((char **)((char *)frame_70 + 0x10)));
      uVar8 = (*((ulong *)((char *)frame_70 + 0x8)));
    }
    (*((ulong *)((char *)frame_88 + 0x8))) = 0;
    (*((undefined1 **)((char *)frame_88 + 0x10))) = (undefined1 *)0x0;
    (*((ulong *)((char *)frame_88 + 0x0))) = 0;
    if (uVar8 != 0) {
      do {
        if (*pcVar13 == ';') {
          uVar1 = (*((ulong *)((char *)frame_88 + 0x0))) >> 1 & 0x7f;
          if (((*((ulong *)((char *)frame_88 + 0x0))) & 1) != 0) {
            uVar1 = (*((ulong *)((char *)frame_88 + 0x8)));
          }
          if (uVar1 != 0) {
                    /* try { // try from 0086a33c to 0086a34b has its CatchHandler @ 0086a53c */
            lift_string_concat_cstr(((ulong *)((char *)frame_88 + 0x0)), "\n#define ", (void *)0x3b);
            uVar1 = (ulong)(local_a0[0] >> 1);
            pcVar3 = (char *)((ulong)local_a0 | 1);
            if ((local_a0[0] & 1) != 0) {
              uVar1 = local_98;
              pcVar3 = (char *)(local_90);
            }
                    /* try { // try from 0086a364 to 0086a36b has its CatchHandler @ 0086a4fc */
            lift_string_append(((lift_string *)frame_b8),pcVar3,uVar1);
            if ((local_a0[0] & 1) != 0) {
              lift_delete(local_90);
            }
            if (((*((ulong *)((char *)frame_88 + 0x0))) & 1) == 0) {
              (*((ulong *)((char *)frame_88 + 0x0))) = (*((ulong *)((char *)frame_88 + 0x0))) & 0xffffffffffff0000;
            }
            else {
              *(*((undefined1 **)((char *)frame_88 + 0x10))) = 0;
              (*((ulong *)((char *)frame_88 + 0x8))) = 0;
            }
          }
        }
        else {
                    /* try { // try from 0086a300 to 0086a30b has its CatchHandler @ 0086a540 */
          lift_string_append((lift_string
                      *)((ulong *)((char *)frame_88 + 0x0)),1,*pcVar13);
        }
        uVar8 = uVar8 - 1;
        pcVar13 = (char *)(pcVar13 + 1);
      } while (uVar8 != 0);
    }
                    /* try { // try from 0086a39c to 0086a3af has its CatchHandler @ 0086a4e8 */
    this_00 = (GLProgram *)
              lift_string_append(((lift_string *)frame_b8),"\n",1);
    if (((*((ulong *)((char *)frame_88 + 0x0))) & 1) != 0) {
      lift_delete((*((undefined1 **)((char *)frame_88 + 0x10))));
      this_00 = (GLProgram *)(extraout_x0);
    }
    if (((byte)((unsigned char *)frame_70)[0] & 1) != 0) {
      lift_delete((*((char **)((char *)frame_70 + 0x10))));
      this_00 = (GLProgram *)(extraout_x0_00);
    }
  }
  pGVar11 = (GLProgram *)(((unsigned char *)self) + 0x14);
  *(undefined4 *)pGVar11 = 0;
  pGVar12 = (GLProgram *)(((unsigned char *)self) + 0x10);
  *(undefined4 *)pGVar12 = 0;
                    /* try { // try from 0086a3e4 to 0086a437 has its CatchHandler @ 0086a4ec */
  if (((param_1 == (char *)0x0) ||
      (this_00 = (GLProgram *)
                 cocos2d_GLProgram_compileShader(this_00,(uint *)pGVar12,0x8b31,param_1,(void *)((lift_string *)frame_b8)),
      ((ulong)this_00 & 1) != 0)) &&
     ((param_2 == (char *)0x0 ||
      (uVar8 = (decltype(uVar8))cocos2d_GLProgram_compileShader(this_00,(uint *)pGVar11,0x8b30,param_2,(void *)((lift_string *)frame_b8)),
      (uVar8 & 1) != 0)))) {
    if (*(int *)pGVar12 != 0) {
      glAttachShader(*(undefined4 *)(((unsigned char *)self) + 0xc));
    }
    if (*(int *)pGVar11 != 0) {
      glAttachShader(*(undefined4 *)(((unsigned char *)self) + 0xc));
    }
    if (*(long *)(((unsigned char *)self) + 0xb8) != 0) {
      puVar4 = (undefined8 *)(*(void **)(((unsigned char *)self) + 0xb0));
      while (puVar4 != (void *)0x0) {
        pvVar10 = (void *)*puVar4;
        lift_delete(puVar4);
        puVar4 = (undefined8 *)(pvVar10);
      }
      lVar6 = *(long *)(((unsigned char *)self) + 0xa8);
      *(undefined8 *)(((unsigned char *)self) + 0xb0) = 0;
      if (lVar6 != 0) {
        lVar7 = 0;
        do {
          *(undefined8 *)(*(long *)(((unsigned char *)self) + 0xa0) + lVar7 * 8) = 0;
          lVar7 = lVar7 + 1;
        } while (lVar6 != lVar7);
      }
      *(undefined8 *)(((unsigned char *)self) + 0xb8) = 0;
    }
    uVar9 = 1;
  }
  else {
    uVar9 = 0;
  }
  if (((byte)((unsigned char *)frame_b8)[0] & 1) != 0) {
    lift_delete((*((void **)((char *)frame_b8 + 0x10))));
  }
  if (*(long *)(lVar2 + 0x28) != local_58) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar9;
}

static lift_fn_register lift_reg_cocos2d_GLProgram_initWithByteArrays_76a208(0x76a208UL, (void *)static_cast<undefined8 (*)(GLProgram *, char *, char *, void *)>(&cocos2d_GLProgram_initWithByteArrays));
