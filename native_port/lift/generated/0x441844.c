#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// updateMCData @ 0x441844

/* CMemCardAccessBase_updateMCData() */

void __thiscall CMemCardAccessBase_updateMCData(CMemCardAccessBase *self)

{
  CMemCardAccessBase *pCVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  long lVar5;
  undefined *puVar6;
  undefined4 uVar7;
  long lVar8;
  long lVar9;
  long lVar10;
  int iVar11;
  long lVar12;
  long lVar13;
  CMemCardAccessBase *pCVar14;
  CVPDataBase *pCVar15;
  long local_88 [9];
  
  puVar6 = (decltype(puVar6))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  lVar5 = tpidr_el0;
  local_88[8] = *(long *)(lVar5 + 0x28);
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441888 to 0044188b has its CatchHandler @ 00441c40 */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  CVPDataBase_UpdateStorageSaveData(pCVar15);
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar6);
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004418ac to 004418af has its CatchHandler @ 00441c3c */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  uVar7 = (decltype(uVar7))CVPDataBase_GetSaveDataNum(pCVar15);
  *(undefined4 *)(((unsigned char *)self) + 0x388) = uVar7;
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar6);
  local_88[4] = 0;
  local_88[0] = 0;
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004418dc to 004418df has its CatchHandler @ 00441c48 */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  local_88[4] = CVPDataBase_GetSaveDataHead(pCVar15,0);
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar6);
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441908 to 0044190b has its CatchHandler @ 00441c44 */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  local_88[0] = CVPDataBase_GetSaveDataMain(pCVar15,0);
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar6);
  local_88[1] = 0;
  local_88[5] = 0;
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441938 to 0044193b has its CatchHandler @ 00441c48 */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  local_88[5] = CVPDataBase_GetSaveDataHead(pCVar15,1);
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar6);
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441964 to 00441967 has its CatchHandler @ 00441c44 */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  local_88[1] = CVPDataBase_GetSaveDataMain(pCVar15,1);
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar6);
  local_88[2] = 0;
  local_88[6] = 0;
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441994 to 00441997 has its CatchHandler @ 00441c48 */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  local_88[6] = CVPDataBase_GetSaveDataHead(pCVar15,2);
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar6);
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004419c0 to 004419c3 has its CatchHandler @ 00441c44 */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  local_88[2] = CVPDataBase_GetSaveDataMain(pCVar15,2);
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar6);
  local_88[3] = 0;
  local_88[7] = 0;
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004419f0 to 004419f3 has its CatchHandler @ 00441c48 */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  local_88[7] = CVPDataBase_GetSaveDataHead(pCVar15,3);
  pCVar15 = (CVPDataBase *)(*(CVPDataBase **)puVar6);
  if (pCVar15 == (CVPDataBase *)0x0) {
    pCVar15 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441a1c to 00441a1f has its CatchHandler @ 00441c44 */
    CVPDataBase_CVPDataBase(pCVar15);
    *(CVPDataBase **)puVar6 = pCVar15;
  }
  local_88[3] = CVPDataBase_GetSaveDataMain(pCVar15,3);
  lVar13 = 0;
  pCVar14 = (CMemCardAccessBase *)(((unsigned char *)self) + 0x1cc);
  do {
    lVar10 = local_88[lVar13 + 4];
    *(long *)(((unsigned char *)self) + lVar13 * 8 + 0x348) = lVar10;
    lVar8 = local_88[lVar13];
    *(long *)(((unsigned char *)self) + lVar13 * 8 + 0x368) = lVar8;
    ((unsigned char *)self)[lVar13 * 0x68 + 0x17d] = (unsigned char)0x0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x194) = 0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x18c) = 0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x1a4) = 0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x19c) = 0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x1b4) = 0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x1ac) = 0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x1c4) = 0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x1bc) = 0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x1d4) = 0;
    *(undefined8 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x1cc) = 0;
    if (lVar10 != 0) {
      ((unsigned char *)self)[lVar13 * 0x68 + 0x17d] = (unsigned char)0x1;
      lVar9 = 0;
      ((unsigned char *)self)[lVar13 * 0x68 + 0x174] = *(unsigned char *)(lVar10 + 0x12);
      ((unsigned char *)self)[lVar13 * 0x68 + 0x175] = *(unsigned char *)(lVar10 + 0xf);
      ((unsigned char *)self)[lVar13 * 0x68 + 0x176] = *(unsigned char *)(lVar10 + 0x10);
      *(undefined4 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x178) = *(undefined4 *)(lVar10 + 4);
      ((unsigned char *)self)[lVar13 * 0x68 + 0x17c] = *(unsigned char *)(lVar10 + 0x11);
      *(undefined4 *)(((unsigned char *)self) + lVar13 * 0x68 + 0x180) = *(undefined4 *)(lVar8 + 8);
      *(int *)(((unsigned char *)self) + lVar13 * 0x68 + 0x184) = (int)*(short *)(lVar8 + 0x178);
      *(int *)(((unsigned char *)self) + lVar13 * 0x68 + 0x188) = (int)*(short *)(lVar10 + 0xc);
      do {
        bVar4 = *(byte *)(lVar8 + *(int *)((long)&DAT_009e2c70 + lVar9) + 0x8a6);
        *(uint *)(((unsigned char *)pCVar14) + lVar9 + -0x40) = (uint)(ulong)bVar4;
        if (bVar4 != 0) {
          lVar10 = (ulong)bVar4 - 1;
          lVar12 = lVar8 + lVar10 * 0xc0;
          iVar11 = *(int *)(lVar12 + 0x10a4) + (uint)*(byte *)(lVar12 + 0x1133) * 200;
          if ((*(short *)(lVar12 + 0x10c6) == 0x34) ||
             (*(short *)(lVar8 + lVar10 * 0xc0 + 0x10c8) == 0x34)) {
            iVar11 = (iVar11 * 0xf) / 100 + iVar11;
          }
          if ((*(short *)(lVar12 + 0x10c6) == 0x35) ||
             (*(short *)(lVar8 + lVar10 * 0xc0 + 0x10c8) == 0x35)) {
            iVar11 = (iVar11 * 0x1e) / 100 + iVar11;
          }
          lVar10 = lVar8 + lVar10 * 0xc0;
          iVar3 = *(int *)(lVar10 + 0x10a8);
          if (89999 < iVar11) {
            iVar11 = 90000;
          }
          pCVar1 = (CMemCardAccessBase *)(((unsigned char *)pCVar14) + lVar9);
          iVar2 = iVar11;
          if (iVar3 <= iVar11) {
            iVar2 = iVar3;
          }
          *(int *)(((unsigned char *)pCVar1) + -0x30) = iVar2;
          *(int *)(((unsigned char *)pCVar1) + -0x20) = iVar11;
          *(undefined4 *)(((unsigned char *)pCVar1) + -0x10) = *(undefined4 *)(lVar12 + 0x10a4);
          *(uint *)pCVar1 = (uint)*(byte *)(lVar10 + 0x10d8);
        }
        lVar9 = lVar9 + 4;
      } while (lVar9 != 0x10);
    }
    lVar13 = lVar13 + 1;
    pCVar14 = (CMemCardAccessBase *)(((unsigned char *)pCVar14) + 0x68);
  } while (lVar13 != 4);
  if (*(long *)(lVar5 + 0x28) != local_88[8]) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMemCardAccessBase_updateMCData(0x341844UL, (void *)static_cast<void (*)(CMemCardAccessBase *)>(&CMemCardAccessBase_updateMCData));
