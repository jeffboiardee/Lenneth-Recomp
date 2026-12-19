#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// decodeEncodedPvr @ 0x85cc34

/* cocos2d_ZipUtils_decodeEncodedPvr(unsigned int*, long) */

void cocos2d_ZipUtils_decodeEncodedPvr(uint *param_1,long param_2)

{
  long lVar1;
  uint uVar2;
  uint uVar3;
  undefined *puVar4;
  undefined *puVar5;
  undefined *puVar6;
  int iVar7;
  int iVar8;
  uint uVar9;
  ulong uVar10;
  ulong uVar11;
  uint uVar12;
  uint uVar13;
  uint uVar14;
  long lVar15;
  
  puVar4 = (decltype(puVar4))lift_load(&PTR_s_uEncryptionKey_00bc4d40, 0, 8);
  puVar6 = (decltype(puVar6))lift_load(&PTR_s_bEncryptionKeyIsValid_00bc2348, 0, 8);
  puVar5 = (decltype(puVar5))lift_load(&PTR_s_uEncryptedPvrKeyParts_00bc15c8, 0, 8);
  if ((*(unsigned char *)lift_load(&PTR_s_bEncryptionKeyIsValid_00bc2348, 0, 8)) == '\0') {
    iVar8 = 6;
    uVar12 = *(uint *)((*(unsigned char **)&PTR_s_uEncryptionKey_00bc4d40) + 0xffc);
    uVar13 = *(uint *)lift_load(&PTR_s_uEncryptionKey_00bc4d40, 0, 8);
    uVar9 = 0;
    do {
      uVar9 = uVar9 + 0x9e3779b9;
      lVar15 = 0;
      uVar3 = uVar9 >> 2 & 3;
      do {
        lVar1 = lVar15 * 4;
        uVar14 = (uint)lVar15;
        uVar2 = *(uint *)((long)(puVar4 + lVar1) + 4);
        lVar15 = lVar15 + 1;
        uVar12 = ((uVar2 << 2 ^ uVar12 >> 5) + (uVar2 >> 3 ^ uVar12 << 4) ^
                 (*(uint *)(puVar5 + (ulong)(uVar14 & 3 ^ uVar3) * 4) ^ uVar12) + (uVar2 ^ uVar9)) +
                 uVar13;
        *(uint *)(puVar4 + lVar1) = uVar12;
        uVar13 = uVar2;
      } while (lVar15 != 0x3ff);
      uVar13 = *(uint *)puVar4;
      iVar8 = iVar8 + -1;
      uVar12 = ((uVar13 << 2 ^ uVar12 >> 5) + (uVar13 >> 3 ^ uVar12 * 0x10) ^
               (*(uint *)(puVar5 + (ulong)(uVar3 ^ 3) * 4) ^ uVar12) + (uVar13 ^ uVar9)) +
               *(int *)(puVar4 + 0xffc);
      *(uint *)(puVar4 + 0xffc) = uVar12;
    } while (iVar8 != 0);
    *puVar6 = 1;
    puVar4 = (decltype(puVar4))lift_load(&PTR_s_uEncryptionKey_00bc4d40, 0, 8);
  }
  *(uint64_t *)&PTR_s_uEncryptionKey_00bc4d40 = (uint64_t)(puVar4);
  if (param_2 < 1) {
    iVar8 = 0;
    uVar11 = 0;
    if (param_2 < 1) {
      return;
    }
  }
  else {
    uVar10 = 0;
    iVar7 = 0;
    do {
      uVar11 = uVar10 + 1;
      iVar8 = 0;
      if (iVar7 < 0x3ff) {
        iVar8 = iVar7 + 1;
      }
      param_1[uVar10] = param_1[uVar10] ^ *(uint *)(puVar4 + (long)iVar7 * 4);
    } while ((uVar11 < 0x200) && (uVar10 = uVar11, iVar7 = iVar8, (long)uVar11 < param_2));
    puVar4 = (decltype(puVar4))lift_load(&PTR_s_uEncryptionKey_00bc4d40, 0, 8);
    if (param_2 <= (long)uVar11) {
      return;
    }
  }
  do {
    uVar10 = uVar11 + 0x40;
    iVar7 = 0;
    if (iVar8 < 0x3ff) {
      iVar7 = iVar8 + 1;
    }
    param_1[uVar11] = param_1[uVar11] ^ *(uint *)(puVar4 + (long)iVar8 * 4);
    uVar11 = uVar10;
    iVar8 = iVar7;
  } while ((long)uVar10 < param_2);
  return;
}


static lift_fn_register lift_reg_cocos2d_ZipUtils_decodeEncodedPvr(0x75cc34UL, (void *)static_cast<void (*)(uint *, long)>(&cocos2d_ZipUtils_decodeEncodedPvr));
