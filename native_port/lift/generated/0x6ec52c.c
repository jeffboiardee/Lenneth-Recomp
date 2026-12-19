// NOTE: hand-fixed: GetExperienceParty (0x3fd928) and SetBattleParamater (0x3fde0c) are called by vaddr (undeclared).
#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetupPartyData @ 0x6ec52c

/* Title_SetupPartyData(int) */

void Title_SetupPartyData(int param_1)

{
  int iVar1;
  byte bVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  int iVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_pPartyData_00bc2b00, 0, 8);
  puVar5 = (undefined8 *)(*(long *)lift_load(&PTR_pPartyData_00bc2b00, 0, 8) + (long)param_1 * 0xec);
  puVar6 = (undefined8 *)((*(unsigned char **)&PTR_PartyInitData_00bc5a30) + (long)param_1 * 0xac);
  *(undefined8 *)((long)puVar5 + 0xe4) = 0;
  *(undefined8 *)((long)puVar5 + 0xdc) = 0;
  puVar5[0x19] = (undefined8)(0);
  puVar5[0x18] = (undefined8)(0);
  puVar5[0x1b] = (undefined8)(0);
  puVar5[0x1a] = (undefined8)(0);
  puVar5[0x15] = (undefined8)(0);
  puVar5[0x14] = (undefined8)(0);
  puVar5[0x17] = (undefined8)(0);
  puVar5[0x16] = (undefined8)(0);
  puVar5[0x11] = (undefined8)(0);
  puVar5[0x10] = (undefined8)(0);
  puVar5[0x13] = (undefined8)(0);
  puVar5[0x12] = (undefined8)(0);
  puVar5[0xd] = (undefined8)(0);
  puVar5[0xc] = (undefined8)(0);
  puVar5[0xf] = (undefined8)(0);
  puVar5[0xe] = (undefined8)(0);
  puVar5[9] = (undefined8)(0);
  puVar5[8] = (undefined8)(0);
  puVar5[0xb] = (undefined8)(0);
  puVar5[10] = (undefined8)(0);
  puVar5[5] = (undefined8)(0);
  puVar5[4] = (undefined8)(0);
  puVar5[7] = (undefined8)(0);
  puVar5[6] = (undefined8)(0);
  puVar5[1] = (undefined8)(0);
  *puVar5 = (undefined8)(0);
  puVar5[3] = (undefined8)(0);
  puVar5[2] = (undefined8)(0);
  puVar4 = (decltype(puVar4))lift_load(&PTR_LevelUpExpTable_00bc4ad0, 0, 8);
  uVar12 = puVar6[2];
  uVar9 = puVar6[5];
  uVar8 = puVar6[4];
  uVar11 = puVar6[1];
  uVar10 = *puVar6;
  puVar5[3] = (undefined8)(puVar6[3]);
  puVar5[2] = (undefined8)(uVar12);
  puVar5[5] = (undefined8)(uVar9);
  puVar5[4] = (undefined8)(uVar8);
  puVar5[1] = (undefined8)(uVar11);
  *puVar5 = (undefined8)(uVar10);
  uVar8 = puVar6[10];
  uVar10 = puVar6[0xd];
  uVar9 = puVar6[0xc];
  uVar12 = puVar6[7];
  uVar11 = puVar6[6];
  uVar14 = puVar6[9];
  uVar13 = puVar6[8];
  puVar5[0xb] = (undefined8)(puVar6[0xb]);
  puVar5[10] = (undefined8)(uVar8);
  puVar5[0xd] = (undefined8)(uVar10);
  puVar5[0xc] = (undefined8)(uVar9);
  puVar5[7] = (undefined8)(uVar12);
  puVar5[6] = (undefined8)(uVar11);
  puVar5[9] = (undefined8)(uVar14);
  puVar5[8] = (undefined8)(uVar13);
  uVar13 = *(undefined8 *)((long)puVar6 + 0xa4);
  uVar12 = *(undefined8 *)((long)puVar6 + 0x9c);
  uVar9 = puVar6[0xf];
  uVar8 = puVar6[0xe];
  uVar11 = puVar6[0x11];
  uVar10 = puVar6[0x10];
  uVar15 = puVar6[0x13];
  uVar14 = puVar6[0x12];
  *(undefined4 *)((long)puVar5 + 0xac) = *(undefined4 *)((long)puVar5 + 4);
  *(undefined8 *)((long)puVar5 + 0xa4) = uVar13;
  *(undefined8 *)((long)puVar5 + 0x9c) = uVar12;
  *(undefined1 *)((long)puVar5 + 0xd9) = 0;
  puVar5[0x11] = (undefined8)(uVar11);
  puVar5[0x10] = (undefined8)(uVar10);
  puVar5[0x13] = (undefined8)(uVar15);
  puVar5[0x12] = (undefined8)(uVar14);
  puVar5[0xf] = (undefined8)(uVar9);
  puVar5[0xe] = (undefined8)(uVar8);
  *(char *)(puVar5 + 0x1b) = -(0xb < *(byte *)(puVar5 + 0x14) - 1);
  iVar1 = *(int *)puVar4;
  *(int *)((long)puVar5 + 0xcc) = iVar1;
  *(undefined2 *)(puVar5 + 0x1a) = 0x14;
  bVar2 = (&DAT_00c13a70)
          [(ulong)*(byte *)(*(long *)lift_load(&PTR_pCDATA_00bc1b98, 0, 8) + 0x5eb) +
           (long)param_1 + (long)param_1 * 2];
  iVar7 = bVar2 - 2;
  if ((1 < bVar2) && (0 < (int)(bVar2 - 1))) {
    lift_fcall(0x3fd928UL, param_1 + 1,iVar1,*(PARTYDATA **)puVar3,
                       (ITEMINITDATA *)lift_load(&PTR_ItemInitData_00bc3af0, 0, 8),false);
    puVar4 = (decltype(puVar4))lift_load(&PTR_ItemInitData_00bc3af0, 0, 8);
    if (bVar2 - 1 != 1) {
      do {
        lift_fcall(0x3fd928UL, param_1 + 1,*(int *)((long)puVar5 + 0xcc),*(PARTYDATA **)puVar3,
                           (ITEMINITDATA *)puVar4,false);
        iVar7 = iVar7 + -1;
      } while (iVar7 != 0);
    }
  }
  lift_fcall(0x3fde0cUL, param_1 + 1,*(PARTYDATA **)puVar3,(ITEMINITDATA *)lift_load(&PTR_ItemInitData_00bc3af0, 0, 8),
                     true);
  return;
}


static lift_fn_register lift_reg_Title_SetupPartyData(0x5ec52cUL, (void *)static_cast<void (*)(int)>(&Title_SetupPartyData));
