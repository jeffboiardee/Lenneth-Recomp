#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getPartState @ 0x409058

/* ss_Player_getPartState(ss::ResluteState&, char const*, int) */

unsigned long __thiscall
ss_Player_getPartState(Player *self,ResluteState *param_1,char *param_2,int param_3)

{
  ulong uVar1;
  int *piVar2;
  long lVar3;
  bool bVar4;
  undefined1 uVar5;
  int iVar6;
  float *pfVar7;
  undefined4 uVar8;
  long lVar9;
  int iVar10;
  long lVar11;
  long lVar12;
  long lVar13;
  long lVar14;
  float fVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
    alignas(8) unsigned char frame_a0[0x18];
  long local_88;
  
  lVar3 = tpidr_el0;
  local_88 = *(long *)(lVar3 + 0x28);
  lVar9 = *(long *)(((unsigned char *)self) + 0x518);
  if (lVar9 == 0) {
    uVar5 = 0;
    goto LAB_0040946c;
  }
  iVar10 = (int)*(float *)(((unsigned char *)self) + 0x544);
  if ((param_3 != -1) && (bVar4 = iVar10 != param_3, iVar10 = param_3, bVar4)) {
    ss_Player_setFrame(self,param_3,0.0);
    lVar9 = *(long *)(((unsigned char *)self) + 0x518);
  }
  lVar13 = (long)*(short *)(*(long *)(lVar9 + 0x38) + 0xc);
  if (0 < lVar13) {
    lVar11 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8);
    lVar14 = 0;
    lVar9 = lVar11 + *(int *)(*(long *)(lVar9 + 0x38) + 4);
LAB_00409114:
    lVar12 = (long)*(int *)(((unsigned char *)self) + lVar14 * 4 + 0xf60);
    iVar6 = strcmp((char *)(lVar11 + *(int *)(lVar9 + lVar12 * 0x1c)),param_2);
    if (iVar6 != 0) goto code_r0x00409130;
    lVar13 = *(long *)(*(long *)(((unsigned char *)self) + 0x520) + lVar12 * 8);
    pfVar7 = (float *)lift_icall((void *)(*(long *)((unsigned char *)self) + 0xa8), self);
    fVar19 = *pfVar7;
    fVar18 = pfVar7[1];
                    /* try { // try from 00409170 to 00409177 has its CatchHandler @ 004094b0 */
    fVar15 = (float)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x58), self);
    fVar20 = *(float *)(lVar13 + 0x500);
                    /* try { // try from 00409188 to 0040918f has its CatchHandler @ 004094ac */
    fVar16 = (float)lift_icall((void *)(*(long *)((unsigned char *)self) + 0x68), self);
    fVar17 = *(float *)(lVar13 + 0x514);
    fVar15 = fVar15 * fVar20;
    *(undefined4 *)param_1 = *(undefined4 *)(lVar13 + 0x540);
    fVar16 = fVar16 * fVar17;
    *(undefined4 *)(((unsigned char *)param_1) + 4) = *(undefined4 *)(lVar13 + 0x544);
    *(float *)(((unsigned char *)param_1) + 8) = fVar19 + fVar15 * *(float *)(lVar13 + 0x530);
    *(float *)(((unsigned char *)param_1) + 0xc) = fVar18 + fVar16 * *(float *)(lVar13 + 0x534);
    *(undefined4 *)(((unsigned char *)param_1) + 0x10) = *(undefined4 *)(lVar13 + 0x550);
    *(undefined4 *)(((unsigned char *)param_1) + 0x14) = *(undefined4 *)(lVar13 + 0x554);
    *(undefined4 *)(((unsigned char *)param_1) + 0x18) = *(undefined4 *)(lVar13 + 0x558);
    *(undefined4 *)(((unsigned char *)param_1) + 0x1c) = *(undefined4 *)(lVar13 + 0x55c);
    *(undefined4 *)(((unsigned char *)param_1) + 0x20) = *(undefined4 *)(lVar13 + 0x560);
    *(undefined4 *)(((unsigned char *)param_1) + 0x24) = *(undefined4 *)(lVar13 + 0x564);
    *(undefined4 *)(((unsigned char *)param_1) + 0x28) = *(undefined4 *)(lVar13 + 0x568);
    *(undefined4 *)(((unsigned char *)param_1) + 0x2c) = *(undefined4 *)(lVar13 + 0x56c);
    *(undefined4 *)(((unsigned char *)param_1) + 0x30) = *(undefined4 *)(lVar13 + 0x570);
    *(undefined4 *)(((unsigned char *)param_1) + 0x34) = *(undefined4 *)(lVar13 + 0x574);
    *(undefined4 *)(((unsigned char *)param_1) + 0x38) = *(undefined4 *)(lVar13 + 0x578);
    *(float *)(((unsigned char *)param_1) + 0x3c) = fVar15 * *(float *)(lVar13 + 0x574);
    *(float *)(((unsigned char *)param_1) + 0x40) = fVar16 * *(float *)(lVar13 + 0x578);
    *(undefined4 *)(((unsigned char *)param_1) + 0x44) = *(undefined4 *)(lVar13 + 0x57c);
    *(undefined4 *)(((unsigned char *)param_1) + 0x48) = *(undefined4 *)(lVar13 + 0x580);
    *(undefined4 *)(((unsigned char *)param_1) + 0x4c) = *(undefined4 *)(lVar13 + 0x584);
    *(undefined4 *)(((unsigned char *)param_1) + 0x50) = *(undefined4 *)(lVar13 + 0x588);
    *(undefined4 *)(((unsigned char *)param_1) + 0x54) = *(undefined4 *)(lVar13 + 0x58c);
    *(undefined4 *)(((unsigned char *)param_1) + 0x58) = *(undefined4 *)(lVar13 + 0x590);
    *(undefined4 *)(((unsigned char *)param_1) + 0x5c) = *(undefined4 *)(lVar13 + 0x594);
    *(undefined4 *)(((unsigned char *)param_1) + 0x60) = *(undefined4 *)(lVar13 + 0x598);
    ((unsigned char *)param_1)[100] = *(unsigned char *)(lVar13 + 0x59c);
    ((unsigned char *)param_1)[0x65] = *(unsigned char *)(lVar13 + 0x59d);
    ((unsigned char *)param_1)[0x66] = *(unsigned char *)(lVar13 + 0x59e);
    lVar9 = lVar9 + lVar12 * 0x1c;
    *(int *)(((unsigned char *)param_1) + 0x68) = (int)*(short *)(lVar9 + 8);
    *(int *)(((unsigned char *)param_1) + 0x6c) = (int)*(short *)(lVar9 + 10);
    *(int *)(((unsigned char *)param_1) + 0x70) = (int)*(short *)(lVar9 + 0xc);
                    /* try { // try from 004092c0 to 004092c7 has its CatchHandler @ 004094a8 */
    lift_string_lift_string(((lift_string *)frame_a0),(char *)(lVar11 + *(int *)(lVar9 + 0x18)));
    uVar1 = (ulong)((byte)((unsigned char *)frame_a0)[0] >> 1);
    if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
      uVar1 = (*((ulong *)((char *)frame_a0 + 0x8)));
    }
    switch(uVar1) {
    case 0:
      *(undefined4 *)(((unsigned char *)param_1) + 0x74) = 0;
      goto joined_r0x004093b4;
    case 3:
      piVar2 = (int *)((ulong)((lift_string *)frame_a0) | 1);
      if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
        piVar2 = (*((int **)((char *)frame_a0 + 0x10)));
      }
      iVar6 = memcmp(piVar2,&DAT_009c94b6,3);
      if (iVar6 != 0) break;
      uVar8 = 1;
LAB_004093b0:
      *(undefined4 *)(((unsigned char *)param_1) + 0x74) = uVar8;
      goto joined_r0x004093b4;
    case 4:
      piVar2 = (int *)((ulong)((lift_string *)frame_a0) | 1);
      if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
        piVar2 = (*((int **)((char *)frame_a0 + 0x10)));
      }
      if (*piVar2 == 0x65756c42) {
        *(undefined4 *)(((unsigned char *)param_1) + 0x74) = 5;
      }
      if (*piVar2 == 0x79617247) {
        uVar8 = 7;
        goto LAB_004093b0;
      }
      break;
    case 5:
      piVar2 = (int *)((ulong)((lift_string *)frame_a0) | 1);
      if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
        piVar2 = (*((int **)((char *)frame_a0 + 0x10)));
      }
      iVar6 = memcmp(piVar2,"Green",5);
      if (iVar6 == 0) {
        uVar8 = 4;
        goto LAB_004093b0;
      }
      break;
    case 6:
      piVar2 = (int *)((ulong)((lift_string *)frame_a0) | 1);
      if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
        piVar2 = (*((int **)((char *)frame_a0 + 0x10)));
      }
      iVar6 = memcmp(piVar2,"Orange",6);
      if (iVar6 == 0) {
        *(undefined4 *)(((unsigned char *)param_1) + 0x74) = 2;
      }
      iVar6 = memcmp(piVar2,"Yellow",6);
      if (iVar6 == 0) {
        *(undefined4 *)(((unsigned char *)param_1) + 0x74) = 3;
      }
      iVar6 = memcmp(piVar2,"Violet",6);
      if (iVar6 == 0) {
        *(undefined4 *)(((unsigned char *)param_1) + 0x74) = 6;
      }
    }
joined_r0x004093b4:
    if (((byte)((unsigned char *)frame_a0)[0] & 1) != 0) {
      lift_delete((*((int **)((char *)frame_a0 + 0x10))));
    }
    uVar5 = 1;
    goto LAB_00409448;
  }
  uVar5 = 0;
  goto LAB_00409448;
code_r0x00409130:
  lVar14 = lVar14 + 1;
  if (lVar13 <= lVar14) goto code_r0x0040913c;
  goto LAB_00409114;
code_r0x0040913c:
  uVar5 = 0;
LAB_00409448:
  if (iVar10 != (int)*(float *)(((unsigned char *)self) + 0x544)) {
    ss_Player_setFrame(self,(int)*(float *)(((unsigned char *)self) + 0x544),0.0);
  }
LAB_0040946c:
  if (*(long *)(lVar3 + 0x28) != local_88) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uVar5;
}


static lift_fn_register lift_reg_ss_Player_getPartState(0x309058UL, (void *)static_cast<unsigned long (*)(Player *, ResluteState *, char *, int)>(&ss_Player_getPartState));
