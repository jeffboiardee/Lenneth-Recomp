#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_0040ea94(void);
// checkUserData @ 0x408ca8

/* ss_Player_checkUserData(int) */

void __thiscall ss_Player_checkUserData(Player *self,int param_1)

{
  ushort *puVar1;
  ushort *puVar2;
  ushort uVar3;
  ushort uVar4;
  int iVar5;
  int iVar6;
  long lVar7;
  long *plVar8;
  uint uVar9;
  long lVar10;
  ushort *puVar11;
  long lVar12;
  uint uVar13;
  Player *local_78;
  Player *pPStack_70;
  long local_68;
  
  lVar7 = tpidr_el0;
  local_68 = *(long *)(lVar7 + 0x28);
  if (*(long *)(((unsigned char *)self) + 0x17f0) != 0) {
    iVar5 = *(int *)(*(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x30) + 0xc);
    if (iVar5 != 0) {
      lVar12 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8);
      iVar5 = *(int *)(lVar12 + iVar5 + (long)param_1 * 4);
      if (iVar5 != 0) {
        puVar11 = (ushort *)(lVar12 + iVar5);
        uVar3 = *puVar11;
        uVar13 = (uint)uVar3;
        if (uVar3 != 0) {
          puVar11 = (ushort *)(puVar11 + 1);
          iVar5 = *(int *)(*(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x38) + 4);
          do {
            uVar3 = *puVar11;
            uVar4 = puVar11[1];
            *(undefined4 *)(((unsigned char *)self) + 0x180c) = 0;
            if ((uVar3 & 1) == 0) {
              uVar9 = 0;
              puVar11 = (ushort *)(puVar11 + 2);
              *(undefined4 *)(((unsigned char *)self) + 0x1810) = 0;
              if ((uVar3 >> 1 & 1) != 0) goto LAB_00408d68;
LAB_00408dfc:
              *(undefined8 *)(((unsigned char *)self) + 0x1814) = 0;
              *(undefined8 *)(((unsigned char *)self) + 0x181c) = 0;
              if ((uVar3 >> 2 & 1) == 0) goto LAB_00408e04;
LAB_00408d98:
              uVar9 = uVar9 | 4;
              *(uint *)(((unsigned char *)self) + 0x180c) = uVar9;
              *(undefined4 *)(((unsigned char *)self) + 0x1824) = *(undefined4 *)puVar11;
              puVar2 = (ushort *)(puVar11 + 2);
              puVar11 = (ushort *)(puVar11 + 4);
              *(undefined4 *)(((unsigned char *)self) + 0x1828) = *(undefined4 *)puVar2;
              if ((uVar3 >> 3 & 1) != 0) goto LAB_00408db8;
LAB_00408e0c:
              lVar10 = 0;
              uVar9 = 0;
            }
            else {
              uVar9 = 1;
              *(undefined4 *)(((unsigned char *)self) + 0x180c) = 1;
              puVar2 = (ushort *)(puVar11 + 2);
              puVar11 = (ushort *)(puVar11 + 4);
              *(undefined4 *)(((unsigned char *)self) + 0x1810) = *(undefined4 *)puVar2;
              if ((uVar3 >> 1 & 1) == 0) goto LAB_00408dfc;
LAB_00408d68:
              uVar9 = uVar9 | 2;
              *(uint *)(((unsigned char *)self) + 0x180c) = uVar9;
              *(undefined4 *)(((unsigned char *)self) + 0x1814) = *(undefined4 *)puVar11;
              *(undefined4 *)(((unsigned char *)self) + 0x1818) = *(undefined4 *)(puVar11 + 2);
              *(undefined4 *)(((unsigned char *)self) + 0x181c) = *(undefined4 *)(puVar11 + 4);
              puVar2 = (ushort *)(puVar11 + 6);
              puVar11 = (ushort *)(puVar11 + 8);
              *(undefined4 *)(((unsigned char *)self) + 0x1820) = *(undefined4 *)puVar2;
              if ((uVar3 >> 2 & 1) != 0) goto LAB_00408d98;
LAB_00408e04:
              *(undefined8 *)(((unsigned char *)self) + 0x1824) = 0;
              if ((uVar3 >> 3 & 1) == 0) goto LAB_00408e0c;
LAB_00408db8:
              *(uint *)(((unsigned char *)self) + 0x180c) = uVar9 | 8;
              puVar2 = (ushort *)(puVar11 + 2);
              puVar1 = (ushort *)(puVar11 + 1);
              uVar9 = (uint)*puVar11;
              puVar11 = (ushort *)(puVar11 + 3);
              lVar10 = lVar12 + ((long)(int)((uint)*puVar2 << 0x10) | (ulong)*puVar1);
            }
            *(long *)(((unsigned char *)self) + 0x1830) = lVar10;
            *(uint *)(((unsigned char *)self) + 0x1838) = uVar9;
            iVar6 = *(int *)(lVar12 + iVar5 + (ulong)uVar4 * 0x1c);
            *(int *)(((unsigned char *)self) + 0x1808) = param_1;
            *(long *)(((unsigned char *)self) + 0x1800) = lVar12 + iVar6;
            plVar8 = (long *)(*(long **)(((unsigned char *)self) + 0x17f0));
            local_78 = (Player *)(((unsigned char *)self) + 0x1800);
            pPStack_70 = (Player *)(self);
            if (plVar8 == (long *)0x0) {
                    /* WARNING: Subroutine does not return */
              FUN_0040ea94();
            }
            lift_icall((void *)(*plVar8 + 0x30), plVar8,&pPStack_70,&local_78);
            uVar13 = uVar13 - 1;
          } while (uVar13 != 0);
        }
      }
    }
  }
  if (*(long *)(lVar7 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_ss_Player_checkUserData(0x308ca8UL, (void *)static_cast<void (*)(Player *, int)>(&ss_Player_checkUserData));
