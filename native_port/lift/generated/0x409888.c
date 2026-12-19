#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// changeInstanceAnime @ 0x409888

/* ss_Player_changeInstanceAnime(lift_string const&, lift_string const&, bool, ss::Instance) */

undefined4 __thiscall
ss_Player_changeInstanceAnime(Player *self,byte *param_1,void *param_2,byte param_3,undefined8 *param_5)

{
  size_t __n;
  size_t sVar1;
  undefined4 uVar2;
  unsigned char PVar3;
  alignas(8) unsigned char bVar4[0x18];
  int iVar5;
  int iVar6;
  int iVar7;
  long lVar8;
  ulong uVar9;
  byte *__s2;
  Player *__s1;
  Player *__s2_00;
  Player *this_00;
  long lVar10;
  long lVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  
  if (*(long *)(((unsigned char *)self) + 0x518) != 0) {
    lVar8 = *(long *)(*(long *)(((unsigned char *)self) + 0x518) + 0x38);
    lVar10 = (long)*(short *)(lVar8 + 0xc);
    if (0 < lVar10) {
      iVar7 = *(int *)(lVar8 + 4);
      __s2 = (byte *)(*(byte **)(param_1 + 0x10));
      lVar11 = *(long *)(*(long *)(((unsigned char *)self) + 0x4e0) + 8);
      lVar8 = 0;
      if ((*param_1 & 1) == 0) {
        __s2 = (byte *)(param_1 + 1);
      }
      do {
        iVar5 = *(int *)(((unsigned char *)self) + lVar8 * 4 + 0xf60);
        iVar6 = strcmp((char *)(lVar11 + *(int *)(lVar11 + iVar7 + (long)iVar5 * 0x1c)),(char *)__s2
                      );
        if (iVar6 == 0) {
          lVar8 = *(long *)(*(long *)(((unsigned char *)self) + 0x520) + (long)iVar5 * 8);
          this_00 = (Player *)(*(Player **)(lVar8 + 0x5e0));
          if (this_00 == (Player *)0x0) {
            return 0;
          }
          PVar3 = ((unsigned char *)self)[0x500];
          lift_store(&bVar4, (uint64_t)(*(uint64_t *)param_2));
          uVar9 = (ulong)((byte)PVar3 >> 1);
          __n = uVar9;
          if (((byte)PVar3 & 1) != 0) {
            __n = *(size_t *)(((unsigned char *)self) + 0x508);
          }
          sVar1 = (ulong)((byte)lift_load(&bVar4, 0, 1) >> 1);
          if (((byte)lift_load(&bVar4, 0, 1) & 1) != 0) {
            sVar1 = *(size_t *)((char *)param_2 + 8);
          }
          if (__n == sVar1) {
            __s1 = (Player *)(*(Player **)(((unsigned char *)self) + 0x510));
            __s2_00 = (Player *)(*(Player **)((char *)param_2 + 0x10));
            if (((byte)PVar3 & 1) == 0) {
              __s1 = (Player *)(((unsigned char *)self) + 0x501);
            }
            if (((byte)lift_load(&bVar4, 0, 1) & 1) == 0) {
              __s2_00 = (Player *)((char *)param_2 + 1);
            }
            if (((byte)PVar3 & 1) == 0) {
              if (__n == 0) {
                return 0;
              }
              self = (decltype(self))(((unsigned char *)self) + 0x501);
              while ((*(unsigned char *)self) == (*(unsigned char *)__s2_00)) {
                uVar9 = uVar9 - 1;
                self = (decltype(self))(((unsigned char *)self) + 1);
                __s2_00 = (Player *)(((unsigned char *)__s2_00) + 1);
                if (uVar9 == 0) {
                  return 0;
                }
              }
            }
            else {
              if (__n == 0) {
                return 0;
              }
              iVar7 = memcmp(__s1,__s2_00,__n);
              if (iVar7 == 0) {
                return 0;
              }
            }
          }
          ss_Player_play(this_00,param_2,0,0);
          uVar2 = *(undefined4 *)(param_5 + 2);
          uVar13 = param_5[1];
          uVar12 = *param_5;
          lVar10 = *(long *)(lVar8 + 0x5e0);
          *(byte *)(lVar10 + 0x1780) = param_3 & 1;
          *(undefined4 *)(lVar10 + 0x1794) = uVar2;
          *(undefined8 *)(lVar10 + 0x178c) = uVar13;
          *(undefined8 *)(lVar10 + 0x1784) = uVar12;
          *(undefined1 *)(*(long *)(lVar8 + 0x5e0) + 0x555) = 0;
          *(undefined4 *)(lVar8 + 0x5e8) = 0;
          return 1;
        }
        lVar8 = lVar8 + 1;
      } while (lVar8 < lVar10);
    }
  }
  return 0;
}


static lift_fn_register lift_reg_ss_Player_changeInstanceAnime(0x309888UL, (void *)static_cast<undefined4 (*)(Player *, byte *, void *, byte, undefined8 *)>(&ss_Player_changeInstanceAnime));
