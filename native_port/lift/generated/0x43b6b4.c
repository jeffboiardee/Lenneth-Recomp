#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// drawTexts @ 0x43b6b4

/* CMenuOptionLicense_drawTexts(int) */

void __thiscall CMenuOptionLicense_drawTexts(CMenuOptionLicense *self,int param_1)

{
  ulong *puVar1;
  long lVar2;
  undefined *puVar3;
  undefined *puVar4;
  undefined *this_00;
  uint uVar5;
  long lVar6;
  long lVar7;
  byte *pbVar8;
  int iVar9;
  int iVar10;
  ulong uVar11;
  float fVar12;
  float fVar13;
  float fVar14;
  int iVar15;
  float fVar16;
  float fVar17;
  float fVar18;
  float fVar19;
  float fVar20;
  undefined2 local_d8;
  undefined2 local_d6;
  undefined2 local_d4;
  undefined2 local_d2;
  MessageAccess aMStack_d0 [40];
  long local_a8;
  
  puVar3 = (decltype(puVar3))lift_load(&PTR_s_instance__00bc4630, 0, 8);
  lVar2 = tpidr_el0;
  local_a8 = *(long *)(lVar2 + 0x28);
  if (*(long *)(((unsigned char *)self) + 0x80) != 0) {
    XpFont_setFontType((XpFont *)lift_load(&PTR_s_instance__00bc4630, 0, 8),8);
    XpFont_setColorType((XpFont *)puVar3,0);
    XpFont_setColorNo((XpFont *)puVar3,0);
    XpFont_setAlphaAdr((XpFont *)puVar3,param_1,-1);
    XpFont_setShadow((XpFont *)puVar3,0.0);
    fVar16 = *(float *)(((unsigned char *)self) + 0xcc);
    fVar17 = *(float *)(((unsigned char *)self) + 0xd0);
    MessageAccess_MessageAccess(aMStack_d0);
    this_00 = (decltype(this_00))lift_load(&PTR_s_instance__00bc4630, 0, 8);
    puVar4 = (decltype(puVar4))lift_load(&PTR_OdTable_00bc2c68, 0, 8);
    puVar3 = (decltype(puVar3))lift_load(&PTR_obi_00bc06b8, 0, 8);
    iVar9 = *(int *)(((unsigned char *)self) + 0xdc);
    iVar10 = *(int *)(((unsigned char *)self) + 0xe0);
    lVar6 = *(long *)(((unsigned char *)self) + 0x90);
    lVar7 = *(long *)(((unsigned char *)self) + 0x98);
    puVar1 = (ulong *)((*(unsigned char **)&PTR_OdTable_00bc2c68) + (long)*(int *)lift_load(&PTR_obi_00bc06b8, 0, 8) * 0xa00 + 0x10);
    if (lVar7 != lVar6) {
      fVar14 = *(float *)(((unsigned char *)self) + 0xd0);
      fVar16 = fVar16 * 20.0;
      fVar12 = *(float *)(*(long *)(((unsigned char *)self) + 0x80) + 0xdc);
      iVar15 = *(int *)(((unsigned char *)self) + 0xe8);
      fVar20 = (float)iVar10;
      uVar11 = 0;
      do {
        fVar18 = (fVar17 * 24.0 * lift_f32lo((uint64_t)(uVar11)) + fVar20) - fVar12 * fVar14;
        if ((fVar20 <= fVar17 * 24.0 + fVar18 + 2.0) && (fVar18 <= fVar20 + (float)iVar15 + 2.0)) {
          pbVar8 = (byte *)(lVar6 + uVar11 * 0x18);
          if ((*pbVar8 & 1) == 0) {
            pbVar8 = (byte *)(pbVar8 + 1);
          }
          else {
            pbVar8 = (byte *)(*(byte **)(lVar6 + uVar11 * 0x18 + 0x10));
          }
          MessageAccess_setCurrentPtrTop(aMStack_d0,pbVar8);
          fVar19 = (float)iVar9;
          while (uVar5 = (decltype(uVar5))MessageAccess_getCh(aMStack_d0), uVar5 != 0) {
            if (uVar5 == 0x3000) {
              fVar19 = fVar16 + fVar19;
            }
            else if (uVar5 == 0x20) {
              fVar19 = fVar16 * 0.5 + fVar19;
            }
            else if (*(ulong *)(((unsigned char *)self) + 0xb8) < *(ulong *)(((unsigned char *)self) + 0xc0)) {
              fVar13 = (float)XpFont_drawCh((XpFont *)this_00,puVar1,(uchar **)(((unsigned char *)self) + 0xb8),fVar19
                                             ,fVar18,fVar16,fVar16,uVar5);
              fVar19 = fVar19 + fVar13 + 0.5;
            }
          }
          lVar6 = *(long *)(((unsigned char *)self) + 0x90);
          lVar7 = *(long *)(((unsigned char *)self) + 0x98);
        }
        uVar11 = (ulong)((int)uVar11 + 1);
      } while (uVar11 < (ulong)((lVar7 - lVar6 >> 3) * -0x5555555555555555));
      iVar9 = *(int *)(((unsigned char *)self) + 0xdc);
      iVar10 = *(int *)(((unsigned char *)self) + 0xe0);
    }
    local_d8 = (undefined2)iVar9;
    local_d6 = (undefined2)iVar10;
    local_d4 = (undefined2)*(undefined4 *)(((unsigned char *)self) + 0xe4);
    local_d2 = (undefined2)*(undefined4 *)(((unsigned char *)self) + 0xe8);
    xpSetPrimDrawArea(puVar1,(uchar **)(((unsigned char *)self) + 0xb8),(PS1_RECT *)&local_d8);
    xpSetPrimDrawExFbGrp
              ((ulong *)(puVar4 + (long)*(int *)puVar3 * 0xa00 + 8),(uchar **)(((unsigned char *)self) + 0xb8),1);
  }
  if (*(long *)(lVar2 + 0x28) != local_a8) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuOptionLicense_drawTexts(0x33b6b4UL, (void *)static_cast<void (*)(CMenuOptionLicense *, int)>(&CMenuOptionLicense_drawTexts));
