#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// AddFont @ 0x3e7698

/* CSprSSBP_StInfoSSAE_AddFont(char const*, int, int, int) */

StInfoSSAE * __thiscall
CSprSSBP_StInfoSSAE_AddFont(StInfoSSAE *self,char *param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  Player *this_00;
  long *plVar3;
  float *pfVar4;
  void *pvVar5;
  long lVar6;
  FLabel *this_01;
  uint uVar7;
  float fVar8;
  float fVar9;
  
  iVar1 = *(int *)(((unsigned char *)self) + 0x4c8);
  if (0 < iVar1) {
    lVar6 = 0;
    do {
      iVar2 = strcmp(*(char **)(((unsigned char *)self) + lVar6 * 8 + 0x4d0),param_1);
      if (iVar2 == 0) {
        if (*(long *)(((unsigned char *)self) + 0x30) == 0) {
          return (StInfoSSAE *)0x0;
        }
        this_00 = (Player *)(*(Player **)(*(long *)(((unsigned char *)self) + 0x30) + 0x48));
        if (this_00 == (Player *)0x0) {
          return (StInfoSSAE *)0x0;
        }
        plVar3 = (long *)ss_Player_getSpriteData(this_00,(int)lVar6);
        if (plVar3 == (long *)0x0) {
          return (StInfoSSAE *)0x0;
        }
        lVar6 = (long)(int)*(uint *)(((unsigned char *)self) + 0x30d0);
        if (0x7f < *(uint *)(((unsigned char *)self) + 0x30d0)) {
          return (StInfoSSAE *)0x0;
        }
        this_01 = (FLabel *)(*(FLabel **)(((unsigned char *)self) + lVar6 * 0x50 + 0x8d8));
        if (this_01 != (FLabel *)0x0) {
          FLabel_dtor(this_01);
          lift_delete(this_01);
          lVar6 = (long)*(int *)(((unsigned char *)self) + 0x30d0);
        }
        *(undefined8 *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8d8) = 0;
        lift_icall((void *)(*plVar3 + 0xa8), plVar3);
                    /* try { // try from 003e7790 to 003e7797 has its CatchHandler @ 003e7a00 */
        pfVar4 = (float *)lift_icall((void *)(*plVar3 + 0x148), plVar3);
        lVar6 = (long)*(int *)(((unsigned char *)self) + 0x30d0);
        fVar9 = *pfVar4;
        fVar8 = pfVar4[1];
        uVar7 = *(uint *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8e8);
        if (9 < uVar7) {
          uVar7 = 0;
          *(undefined4 *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8e8) = 0;
        }
                    /* try { // try from 003e77c4 to 003e77cb has its CatchHandler @ 003e7a04 */
        pvVar5 = (decltype(pvVar5))lift_new(0x90);
                    /* try { // try from 003e781c to 003e7833 has its CatchHandler @ 003e79ec */
        /* NOTE: hand-fixed: FLabel::FLabel(Node*, float, float, uint, int, int, bool, bool, FONT_TYPE, char const*, ...)
           (ELF 0x3aabc0, disasm 0x2e77c4-0x2e7830): this = new label, parent = sprite part, font type from the int table
           at 0x8c76fc, format string at 0x93a3e5 on the stack. Ghidra scrambled the float/int order. */
        reinterpret_cast<void (*)(void *, void *, float, float, unsigned, int, int, bool, bool, int, const char *, ...)>(
            lift_resolve(0x3aabc0UL))(pvVar5, plVar3, (float)*(int *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8e0),
            (float)(0x2cf - *(int *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8e4)), 0u,
            *(int *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8ec), *(int *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8f0),
            ((unsigned char *)self)[lVar6 * 0x50 + 0x8f4] != 0, ((unsigned char *)self)[lVar6 * 0x50 + 0x900] != 0,
            *(int *)&LIFT_DATA_AT(0x8c76fcUL + (unsigned long)uVar7 * 4), (const char *)&LIFT_DATA_AT(0x93a3e5UL));
        iVar1 = *(int *)(((unsigned char *)self) + 0x30d0);
        *(void **)(((unsigned char *)self) + (long)iVar1 * 0x50 + 0x8d0 + 8) = pvVar5;
        *(int *)(((unsigned char *)self) + (long)iVar1 * 0x50 + 0x8d0) = iVar1;
                    /* try { // try from 003e7864 to 003e79cf has its CatchHandler @ 003e7a04 */
        FLabel_setAlpha(*(FLabel **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d8),
                         (uint)(byte)((unsigned char *)self)[lVar6 * 0x50 + 0x90b]);
        uVar7 = *(uint *)(((unsigned char *)self) + lVar6 * 0x50 + 0x908);
        FLabel_setColor(*(FLabel **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d8),
                         uVar7 >> 0x10 & 0xff,uVar7 >> 8 & 0xff,uVar7 & 0xff);
        uVar7 = *(uint *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8fc);
        FLabel_setShadowColor(*(FLabel **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d8),
                   uVar7 >> 0x10 & 0xff,uVar7 >> 8 & 0xff,uVar7 & 0xff);
        FLabel_setPosition(*(FLabel **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d8),
                            fVar9 + (float)*(int *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8e0),
                            719.0 - (fVar8 + (float)*(int *)(((unsigned char *)self) + lVar6 * 0x50 + 0x8e4)));
        FLabel_setScaleX(*(FLabel **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d8),
                          *(float *)(((unsigned char *)self) + lVar6 * 0x50 + 0x90c));
        FLabel_setScaleY(*(FLabel **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d8),
                          *(float *)(((unsigned char *)self) + lVar6 * 0x50 + 0x910));
        FLabel_setOrder(*(FLabel **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d8),
                         (int)(*(float *)(((unsigned char *)self) + 0x44) + (float)param_4));
        FLabel_setDrawType(*(FLabel **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d8),
                            (&DAT_009c76f1)
                            [(long)*(int *)(((unsigned char *)self) + lVar6 * 0x50 + 0x918) * 3 +
                             (long)*(int *)(((unsigned char *)self) + lVar6 * 0x50 + 0x914)]);
        FLabel_setSpace(*(FLabel **)(((unsigned char *)self) + (long)*(int *)(((unsigned char *)self) + 0x30d0) * 0x50 + 0x8d8),
                         *(float *)(((unsigned char *)self) + lVar6 * 0x50 + 0x91c) + 1.0);
        iVar1 = *(int *)(((unsigned char *)self) + 0x30d0);
        *(int *)(((unsigned char *)self) + 0x30d0) = iVar1 + 1;
        return (StInfoSSAE *)(((unsigned char *)self) + (long)iVar1 * 0x50 + 0x8d0);
      }
      lVar6 = lVar6 + 1;
    } while (lVar6 < iVar1);
  }
  return (StInfoSSAE *)0x0;
}


static lift_fn_register lift_reg_CSprSSBP_StInfoSSAE_AddFont(0x2e7698UL, (void *)static_cast<StInfoSSAE * (*)(StInfoSSAE *, char *, int, int, int)>(&CSprSSBP_StInfoSSAE_AddFont));
