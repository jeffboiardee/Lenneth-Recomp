#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// addLine @ 0x4bb064

/* CommonDialogTextDisp_addLine(char const*, float, float, unsigned int, float, unsigned int, int,
   int) */

void __thiscall
CommonDialogTextDisp_addLine(CommonDialogTextDisp *self,char *param_1,float param_2,float param_3,uint param_4,
          float param_5,uint param_6,int param_7,int param_8)

{
  ulong *puVar1;
  long lVar2;
  ulong __n;
  void *__src;
  size_t sVar3;
  void *__dest;
  ulong uVar4;
    alignas(8) unsigned char frame_b0[0x18];
  undefined8 local_98;
  uint uStack_90;
  float fStack_8c;
  uint uStack_88;
  int iStack_84;
  int iStack_80;
  long local_78;
  
  lVar2 = tpidr_el0;
  local_78 = *(long *)(lVar2 + 0x28);
  (*((ulong *)((char *)frame_b0 + 0x8))) = 0;
  (*((ulong *)((char *)frame_b0 + 0x0))) = 0;
  local_98 = 0;
  (*((void **)((char *)frame_b0 + 0x10))) = (void *)0x0;
  uStack_90 = 0;
  fStack_8c = 1.0;
  uStack_88 = 0;
  iStack_84 = 0;
  iStack_80 = 0;
  sVar3 = strlen(param_1);
                    /* try { // try from 004bb0d8 to 004bb137 has its CatchHandler @ 004bb224 */
  lift_string_assign((lift_string *)((ulong *)((char *)frame_b0 + 0x0))
         ,param_1,sVar3);
  __src = (*((void **)((char *)frame_b0 + 0x10)));
  __n = (*((ulong *)((char *)frame_b0 + 0x8)));
  local_98 = CONCAT44(param_3,param_2);
  puVar1 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x30));
  uStack_90 = param_4;
  fStack_8c = param_5;
  uStack_88 = param_6;
  iStack_84 = param_7;
  iStack_80 = param_8;
  if (puVar1 == *(ulong **)(((unsigned char *)self) + 0x38)) {
    lift_vector_push_back<CommonDialogTextDisp::SINGE_LINE_TEXT>((void
                *)(((unsigned char *)self) + 0x28),(SINGE_LINE_TEXT *)((ulong *)((char *)frame_b0 + 0x0)));
    goto joined_r0x004bb13c;
  }
  *puVar1 = 0;
  puVar1[1] = 0;
  puVar1[2] = 0;
  if (((*((ulong *)((char *)frame_b0 + 0x0))) & 1) == 0) {
    puVar1[2] = (ulong)(*((void **)((char *)frame_b0 + 0x10)));
    puVar1[1] = (*((ulong *)((char *)frame_b0 + 0x8)));
    *puVar1 = (*((ulong *)((char *)frame_b0 + 0x0)));
  }
  else {
    if (0xffffffffffffffef < (*((ulong *)((char *)frame_b0 + 0x8)))) {
                    /* try { // try from 004bb208 to 004bb20f has its CatchHandler @ 004bb210 */
                    /* WARNING: Subroutine does not return */
      lift_unreachable();
    }
    if ((*((ulong *)((char *)frame_b0 + 0x8))) < 0x17) {
      __dest = (void *)((long)puVar1 + 1);
      *(char *)puVar1 = (char)((int)(*((ulong *)((char *)frame_b0 + 0x8))) << 1);
      if ((*((ulong *)((char *)frame_b0 + 0x8))) != 0) goto LAB_004bb1c8;
    }
    else {
      uVar4 = (*((ulong *)((char *)frame_b0 + 0x8))) + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 004bb1b0 to 004bb1b7 has its CatchHandler @ 004bb210 */
      __dest = (decltype(__dest))lift_new(uVar4);
      puVar1[1] = __n;
      puVar1[2] = (ulong)__dest;
      *puVar1 = uVar4 | 1;
LAB_004bb1c8:
      memcpy(__dest,__src,__n);
    }
    *(undefined1 *)((long)__dest + __n) = 0;
  }
  *(ulong *)((long)puVar1 + 0x2c) = CONCAT44(iStack_80,iStack_84);
  *(ulong *)((long)puVar1 + 0x24) = CONCAT44(uStack_88,fStack_8c);
  puVar1[4] = CONCAT44(fStack_8c,uStack_90);
  puVar1[3] = local_98;
  *(ulong **)(((unsigned char *)self) + 0x30) = puVar1 + 7;
joined_r0x004bb13c:
  if (((*((ulong *)((char *)frame_b0 + 0x0))) & 1) != 0) {
    lift_delete((*((void **)((char *)frame_b0 + 0x10))));
  }
  if (*(long *)(lVar2 + 0x28) != local_78) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CommonDialogTextDisp_addLine(0x3bb064UL, (void *)static_cast<void (*)(CommonDialogTextDisp *, char *, float, float, uint, float, uint, int, int)>(&CommonDialogTextDisp_addLine));
