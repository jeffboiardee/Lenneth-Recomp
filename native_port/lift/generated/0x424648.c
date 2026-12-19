#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
void _saveBinary(unsigned char *, int, char *, int);
// Save @ 0x424648

/* CVPSystemData_Save() */

void CVPSystemData_Save(void)

{
  StSaveData *pSVar1;
  ulong *puVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int iVar8;
  undefined4 uVar9;
  long lVar10;
  undefined *puVar11;
  undefined *puVar12;
  tm *ptVar13;
  uchar *__dest;
  long lVar14;
  uint uVar15;
  CVPDataBase *pCVar16;
  StSaveData *pSVar17;
  time_t local_50;
  long local_48;
  
  puVar11 = (decltype(puVar11))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  lVar10 = tpidr_el0;
  local_48 = *(long *)(lVar10 + 0x28);
  pCVar16 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (pCVar16 == (CVPDataBase *)0x0) {
    pCVar16 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00424688 to 0042468b has its CatchHandler @ 00424998 */
    CVPDataBase_CVPDataBase(pCVar16);
    *(CVPDataBase **)puVar11 = pCVar16;
  }
  puVar12 = (decltype(puVar12))lift_load(&PTR_s_pInstance_00bc5e48, 0, 8);
  uVar9 = *(undefined4 *)(((unsigned char *)pCVar16) + 4);
  pSVar17 = (StSaveData *)(*(StSaveData **)lift_load(&PTR_s_pInstance_00bc5e48, 0, 8));
  if (pSVar17 == (StSaveData *)0x0) {
    pSVar17 = (StSaveData *)(lift_new(0x594));
    StSaveData_StSaveData(pSVar17);
    *(StSaveData **)puVar12 = pSVar17;
  }
  *(undefined4 *)pSVar17 = uVar9;
  pSVar17 = (StSaveData *)(*(StSaveData **)puVar12);
  uVar9 = *(undefined4 *)(((unsigned char *)pCVar16) + 8);
  if (pSVar17 == (StSaveData *)0x0) {
    pSVar17 = (StSaveData *)(lift_new(0x594));
    StSaveData_StSaveData(pSVar17);
    *(StSaveData **)puVar12 = pSVar17;
  }
  *(undefined4 *)(((unsigned char *)pSVar17) + 4) = uVar9;
  pSVar17 = (StSaveData *)(*(StSaveData **)puVar12);
  uVar9 = *(undefined4 *)(((unsigned char *)pCVar16) + 0xc);
  if (pSVar17 == (StSaveData *)0x0) {
    pSVar17 = (StSaveData *)(lift_new(0x594));
    StSaveData_StSaveData(pSVar17);
    *(StSaveData **)puVar12 = pSVar17;
  }
  *(undefined4 *)(((unsigned char *)pSVar17) + 8) = uVar9;
  *(undefined4 *)(((unsigned char *)pSVar17) + 0xc) = *(undefined4 *)(((unsigned char *)pCVar16) + 0x1c);
  *(undefined4 *)(((unsigned char *)pSVar17) + 0x10) = *(undefined4 *)(((unsigned char *)pCVar16) + 0x10);
  *(undefined4 *)(((unsigned char *)pSVar17) + 0x14) = *(undefined4 *)(((unsigned char *)pCVar16) + 0x18);
  *(undefined4 *)(((unsigned char *)pSVar17) + 0x18) = *(undefined4 *)(((unsigned char *)pCVar16) + 0x14);
  local_50 = time((time_t *)0x0);
  ptVar13 = (tm *)(localtime(&local_50));
  iVar3 = ptVar13->tm_mon;
  iVar6 = ptVar13->tm_year;
  iVar4 = ptVar13->tm_sec;
  iVar7 = ptVar13->tm_min;
  iVar5 = ptVar13->tm_hour;
  iVar8 = ptVar13->tm_mday;
  pSVar17 = (StSaveData *)(*(StSaveData **)puVar12);
  if (pSVar17 == (StSaveData *)0x0) {
    pSVar17 = (StSaveData *)(lift_new(0x594));
    StSaveData_StSaveData(pSVar17);
    *(StSaveData **)puVar12 = pSVar17;
  }
  *(int *)(((unsigned char *)pSVar17) + 0x100) = iVar3 * 100 + iVar6 * 10000 + iVar8 + 0x121eb24;
  *(int *)(((unsigned char *)pSVar17) + 0x104) = iVar5 * 10000 + iVar7 * 100 + iVar4;
  *(undefined4 *)(((unsigned char *)pSVar17) + 0x590) = 0;
  if (*(long *)puVar11 == 0) {
    pCVar16 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 004247ac to 004247af has its CatchHandler @ 00424994 */
    CVPDataBase_CVPDataBase(pCVar16);
    pSVar17 = (StSaveData *)(*(StSaveData **)puVar12);
    *(CVPDataBase **)puVar11 = pCVar16;
    if (pSVar17 == (StSaveData *)0x0) {
      pSVar17 = (StSaveData *)(lift_new(0x594));
      StSaveData_StSaveData(pSVar17);
      *(StSaveData **)puVar12 = pSVar17;
    }
  }
  lVar14 = 0;
  uVar15 = 0xffffffff;
  do {
    pSVar1 = (StSaveData *)(((unsigned char *)pSVar17) + lVar14);
    lVar14 = lVar14 + 1;
    uVar15 = *(uint *)(&DAT_009dcda4 + (ulong)(uVar15 & 0xff ^ (uint)*(unsigned char *)pSVar1) * 4) ^
             uVar15 >> 8;
  } while ((int)lVar14 != 0x594);
  if (pSVar17 == (StSaveData *)0x0) {
    pSVar17 = (StSaveData *)(lift_new(0x594));
    StSaveData_StSaveData(pSVar17);
    *(StSaveData **)puVar12 = pSVar17;
  }
  *(uint *)(((unsigned char *)pSVar17) + 0x590) = ~uVar15;
  __dest = (uchar *)(malloc(0x594));
  memcpy(__dest,pSVar17,0x594);
  lVar14 = 0;
  do {
    puVar2 = (ulong *)(__dest + lVar14);
    lVar14 = lVar14 + 0x20;
    puVar2[1] = puVar2[1] ^ 0x8080808080808080;
    *puVar2 = *puVar2 ^ 0x8080808080808080;
    puVar2[3] = puVar2[3] ^ 0x8080808080808080;
    puVar2[2] = puVar2[2] ^ 0x8080808080808080;
  } while (lVar14 != 0x580);
  __dest[0x580] = __dest[0x580] ^ 0x80;
  __dest[0x581] = __dest[0x581] ^ 0x80;
  __dest[0x583] = __dest[0x583] ^ 0x80;
  __dest[0x582] = __dest[0x582] ^ 0x80;
  __dest[0x584] = __dest[0x584] ^ 0x80;
  __dest[0x586] = __dest[0x586] ^ 0x80;
  __dest[0x585] = __dest[0x585] ^ 0x80;
  __dest[0x587] = __dest[0x587] ^ 0x80;
  __dest[0x589] = __dest[0x589] ^ 0x80;
  __dest[0x588] = __dest[0x588] ^ 0x80;
  __dest[0x58a] = __dest[0x58a] ^ 0x80;
  __dest[0x58c] = __dest[0x58c] ^ 0x80;
  __dest[0x58b] = __dest[0x58b] ^ 0x80;
  __dest[0x58d] = __dest[0x58d] ^ 0x80;
  __dest[0x58f] = __dest[0x58f] ^ 0x80;
  __dest[0x58e] = __dest[0x58e] ^ 0x80;
  __dest[0x590] = __dest[0x590] ^ 0x80;
  __dest[0x592] = __dest[0x592] ^ 0x80;
  __dest[0x591] = __dest[0x591] ^ 0x80;
  __dest[0x593] = __dest[0x593] ^ 0x80;
  _saveBinary(__dest,0x594,"VP_SYSTEMDATA",0);
  if (*(long *)(lVar10 + 0x28) != local_48) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CVPSystemData_Save(0x324648UL, (void *)static_cast<void (*)()>(&CVPSystemData_Save));
