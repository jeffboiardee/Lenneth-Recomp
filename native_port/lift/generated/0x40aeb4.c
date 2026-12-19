#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
long FUN_003ea158(...);
long NEON_ucvtf(...);
// init @ 0x40aeb4

/* ss_CellCache_init(ss::ProjectData const*, lift_string const&) */

void __thiscall ss_CellCache_init(CellCache *self,ProjectData *param_1,void *param_2)

{
  byte *pbVar1;
  undefined8 *puVar2;
  byte *pbVar3;
  byte bVar4;
  int iVar5;
  long lVar6;
  float fVar7;
  float fVar8;
  lift_string *pbVar9;
  byte *pbVar10;
  CellRef *pCVar11;
  ulong uVar12;
  long lVar13;
  lift_string *pbVar14;
  long lVar15;
  ProjectData *pPVar16;
  CellRef *local_88;
    alignas(8) unsigned char frame_80[0x18];
  long local_68;
  
  lVar6 = tpidr_el0;
  local_68 = *(long *)(lVar6 + 0x28);
  *(undefined8 *)(((unsigned char *)self) + 0x20) = *(undefined8 *)(((unsigned char *)self) + 0x18);
  pbVar1 = (byte *)(*(byte **)self);
  pbVar3 = (byte *)(*(byte **)(((unsigned char *)self) + 8));
  *(undefined8 *)(((unsigned char *)self) + 0x38) = *(undefined8 *)(((unsigned char *)self) + 0x30);
  if (pbVar3 != pbVar1) {
    bVar4 = pbVar3[-0x18];
    pbVar10 = (byte *)(pbVar3 + -0x18);
    while( true ) {
      if ((bVar4 & 1) != 0) {
        lift_delete(*(void **)(pbVar3 + -8));
      }
      if (pbVar1 == pbVar10) break;
      bVar4 = pbVar10[-0x18];
      pbVar3 = (byte *)(pbVar10);
      pbVar10 = (byte *)(pbVar10 + -0x18);
    }
  }
  *(byte **)(((unsigned char *)self) + 8) = pbVar1;
  if (0 < *(short *)(((unsigned char *)param_1) + 0x1c)) {
    lVar15 = 0;
    pPVar16 = (ProjectData *)(((unsigned char *)param_1) + *(int *)(((unsigned char *)param_1) + 0x10));
    do {
      iVar5 = *(int *)(((unsigned char *)pPVar16) + 4);
      if ((ulong)(*(long *)(((unsigned char *)self) + 0x20) - *(long *)(((unsigned char *)self) + 0x18) >> 3) <=
          (ulong)(long)*(short *)(((unsigned char *)param_1) + (long)iVar5 + 8)) {
        lift_string_lift_string
                  (((lift_string *)frame_80),(char *)(((unsigned char *)param_1) + *(int *)(((unsigned char *)param_1) + (long)iVar5 + 4)));
                    /* try { // try from 0040afc4 to 0040afd3 has its CatchHandler @ 0040b124 */
        ss_CellCache_addTexture(self,((lift_string *)frame_80),param_2,(long)*(short *)(((unsigned char *)param_1) + (long)iVar5 + 10),
                   (long)*(short *)(((unsigned char *)param_1) + (long)iVar5 + 0xc));
        if (((byte)((unsigned char *)frame_80)[0] & 1) != 0) {
          lift_delete((*((void **)((char *)frame_80 + 0x10))));
        }
      }
      pCVar11 = (CellRef *)(lift_new(0x38));
      *(undefined8 *)(((unsigned char *)pCVar11) + 8) = 0;
      *(undefined8 *)pCVar11 = 0;
      *(undefined8 *)(((unsigned char *)pCVar11) + 0x28) = 0;
      *(undefined8 *)(((unsigned char *)pCVar11) + 0x20) = 0;
      *(undefined8 *)(((unsigned char *)pCVar11) + 0x30) = 0;
      *(undefined8 *)(((unsigned char *)pCVar11) + 0x18) = 0;
      *(undefined8 *)(((unsigned char *)pCVar11) + 0x10) = 0;
                    /* try { // try from 0040b004 to 0040b007 has its CatchHandler @ 0040b144 */
      cocos2d_Rect_Rect((Rect *)(((unsigned char *)pCVar11) + 0x10));
      *(undefined8 *)(((unsigned char *)pCVar11) + 0x20) = 0;
      *(undefined8 *)(((unsigned char *)pCVar11) + 0x28) = 0;
      *(undefined8 *)(((unsigned char *)pCVar11) + 0x30) = 0;
      *(ProjectData **)pCVar11 = pPVar16;
      uVar12 = (ulong)*(short *)(((unsigned char *)param_1) + (long)iVar5 + 8);
      local_88 = (CellRef *)(pCVar11);
      if ((ulong)(*(long *)(((unsigned char *)self) + 0x20) - *(long *)(((unsigned char *)self) + 0x18) >> 3) <= uVar12) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      *(undefined8 *)(((unsigned char *)pCVar11) + 8) = *(undefined8 *)(*(long *)(((unsigned char *)self) + 0x18) + uVar12 * 8);
      lVar13 = *(long *)self;
      if ((ulong)((*(long *)(((unsigned char *)self) + 8) - lVar13 >> 3) * -0x5555555555555555) <= uVar12) {
                    /* WARNING: Subroutine does not return */
        FUN_003ea158("vector");
      }
      pbVar14 = (lift_string *)
                (lVar13 + uVar12 * 0x18);
      if (pbVar14 !=
          (lift_string *)
          (((unsigned char *)pCVar11) + 0x20)) {
        lVar13 = lVar13 + uVar12 * 0x18;
        uVar12 = (ulong)(*(unsigned char *)pbVar14 >> 1);
        pbVar9 = (lift_string *)((unsigned char *)pbVar14 + 1);
        if ((*(unsigned char *)pbVar14 & 1) != 0) {
          uVar12 = *(ulong *)(lVar13 + 8);
          pbVar9 = *(lift_string
                     **)(lVar13 + 0x10);
        }
        lift_string_assign((lift_string *)
                 (((unsigned char *)pCVar11) + 0x20),(char *)pbVar9,uVar12);
      }
      fVar7 = (float)NEON_ucvtf((uint)*(ushort *)(((unsigned char *)pPVar16) + 0xe));
      fVar8 = (float)NEON_ucvtf((uint)*(ushort *)(((unsigned char *)pPVar16) + 0x10));
      cocos2d_Rect_Rect((Rect *)((lift_string *)frame_80),(float)(int)*(short *)(((unsigned char *)pPVar16) + 10),
                          (float)(int)*(short *)(((unsigned char *)pPVar16) + 0xc),fVar7,fVar8);
                    /* try { // try from 0040b0b8 to 0040b0bf has its CatchHandler @ 0040b138 */
      cocos2d_Rect_assign((Rect *)(((unsigned char *)local_88) + 0x10),(Rect *)((lift_string *)frame_80));
      puVar2 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x38));
      if (puVar2 == *(undefined8 **)(((unsigned char *)self) + 0x40)) {
        lift_vector_push_back<CellRef*>((void *)(((unsigned char *)self) + 0x30),
                   &local_88);
      }
      else {
        *puVar2 = (undefined8)(local_88);
        *(undefined8 **)(((unsigned char *)self) + 0x38) = puVar2 + 1;
      }
      lVar15 = lVar15 + 1;
      pPVar16 = (ProjectData *)(((unsigned char *)pPVar16) + 0x2c);
    } while (lVar15 < *(short *)(((unsigned char *)param_1) + 0x1c));
  }
  if (*(long *)(lVar6 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_CellCache_init(0x30aeb4UL, (void *)static_cast<void (*)(CellCache *, ProjectData *, void *)>(&ss_CellCache_init));
