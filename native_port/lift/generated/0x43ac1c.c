#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// loadLicenseTexts @ 0x43ac1c

/* CMenuOptionLicense_loadLicenseTexts() */

void __thiscall CMenuOptionLicense_loadLicenseTexts(CMenuOptionLicense *self)

{
  char *pcVar1;
  ulong *puVar2;
  long lVar3;
  char *pcVar4;
  char *__ptr;
  char *pcVar5;
  char *pcVar6;
  char *pcVar7;
  char *pcVar8;
  char *pcVar9;
  ulong uVar10;
  ulong uVar11;
  ulong uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  char *local_80;
  char *local_78;
  ulong local_70;
  long local_68;
  
  lVar3 = tpidr_el0;
  local_68 = *(long *)(lVar3 + 0x28);
  local_70 = 0;
  __ptr = (char *)CDecompress_allocAndDecodeN((COMPHEADER *)&DAT_009de198,&local_70,0);
  if ((__ptr == (char *)0x0) || (local_70 == 0)) goto LAB_0043ae8c;
  local_80 = (char *)(__ptr);
  local_78 = (char *)(__ptr);
  if (0 < (long)local_70) {
    pcVar1 = (char *)(__ptr + local_70);
    pcVar9 = (char *)(__ptr);
    do {
      pcVar6 = (char *)(local_80);
      if (*local_80 == '\n') {
        puVar2 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x98));
        if ((void *)puVar2 < *(ulong **)(((unsigned char *)self) + 0xa0)) {
          uVar12 = (long)local_80 - (long)pcVar9;
          *puVar2 = 0;
          puVar2[1] = 0;
          puVar2[2] = 0;
          if (0xffffffffffffffef < uVar12) {
                    /* try { // try from 0043aef8 to 0043aeff has its CatchHandler @ 0043af0c */
                    /* WARNING: Subroutine does not return */
            lift_unreachable();
          }
          if (uVar12 < 0x17) {
            pcVar5 = (char *)((long)puVar2 + 1);
            *(char *)puVar2 = (char)((int)uVar12 << 1);
            if (pcVar9 != local_80) goto LAB_0043acf0;
          }
          else {
            uVar11 = uVar12 + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 0043ad48 to 0043ad4f has its CatchHandler @ 0043af1c */
            pcVar5 = (char *)(lift_new(uVar11));
            puVar2[1] = uVar12;
            puVar2[2] = (ulong)pcVar5;
            *puVar2 = uVar11 | 1;
            if (pcVar9 != pcVar6) {
LAB_0043acf0:
              if ((uVar12 < 0x20) ||
                 ((pcVar5 < pcVar6 && (pcVar9 < pcVar6 + ((long)pcVar5 - (long)pcVar9))))) {
                pcVar7 = (char *)(pcVar5);
                pcVar8 = (char *)(pcVar9);
              }
              else {
                uVar10 = uVar12 & 0xffffffffffffffe0;
                pcVar7 = (char *)(pcVar5 + 0x10);
                pcVar8 = (char *)(pcVar9 + uVar10);
                pcVar5 = (char *)(pcVar5 + uVar10);
                pcVar9 = (char *)(pcVar9 + 0x10);
                uVar11 = uVar10;
                do {
                  pcVar4 = (char *)(pcVar9 + -8);
                  uVar13 = *(undefined8 *)(pcVar9 + -0x10);
                  uVar15 = *(undefined8 *)(pcVar9 + 8);
                  uVar14 = *(undefined8 *)pcVar9;
                  uVar11 = uVar11 - 0x20;
                  pcVar9 = (char *)(pcVar9 + 0x20);
                  *(undefined8 *)(pcVar7 + -8) = *(undefined8 *)pcVar4;
                  *(undefined8 *)(pcVar7 + -0x10) = uVar13;
                  *(undefined8 *)(pcVar7 + 8) = uVar15;
                  *(undefined8 *)pcVar7 = uVar14;
                  pcVar7 = (char *)(pcVar7 + 0x20);
                } while (uVar11 != 0);
                pcVar7 = (char *)(pcVar5);
                if (uVar10 == uVar12) goto LAB_0043ad68;
              }
              do {
                pcVar9 = (char *)(pcVar8 + 1);
                pcVar5 = (char *)(pcVar7 + 1);
                *pcVar7 = *pcVar8;
                pcVar7 = (char *)(pcVar5);
                pcVar8 = (char *)(pcVar9);
              } while (pcVar6 != pcVar9);
            }
          }
LAB_0043ad68:
          *pcVar5 = '\0';
          *(ulong **)(((unsigned char *)self) + 0x98) = puVar2 + 3;
        }
        else {
          lift_vector_string_emplace_range((void *)(((unsigned char *)self) + 0x90),local_78,local_80);
        }
        pcVar9 = (char *)(local_80 + 1);
        local_78 = (char *)(pcVar9);
      }
      else if (*local_80 == '\0') break;
      local_80 = (char *)(local_80 + 1);
    } while (local_80 < pcVar1);
    pcVar1 = (char *)(local_80);
    uVar12 = (long)local_80 - (long)pcVar9;
    if (pcVar9 <= local_80 && uVar12 != 0) {
      puVar2 = (ulong *)(*(ulong **)(((unsigned char *)self) + 0x98));
      if ((void *)puVar2 < *(ulong **)(((unsigned char *)self) + 0xa0)) {
        *puVar2 = 0;
        puVar2[1] = 0;
        puVar2[2] = 0;
        if (0xffffffffffffffef < uVar12) {
                    /* try { // try from 0043af04 to 0043af0b has its CatchHandler @ 0043af14 */
                    /* WARNING: Subroutine does not return */
          lift_unreachable();
        }
        if (uVar12 < 0x17) {
          pcVar6 = (char *)((long)puVar2 + 1);
          *(char *)puVar2 = (char)((int)uVar12 << 1);
          if (pcVar9 != local_80) goto LAB_0043ae00;
        }
        else {
          uVar11 = uVar12 + 0x10 & 0xfffffffffffffff0;
                    /* try { // try from 0043ae58 to 0043ae5f has its CatchHandler @ 0043af14 */
          pcVar6 = (char *)(lift_new(uVar11));
          puVar2[1] = uVar12;
          puVar2[2] = (ulong)pcVar6;
          *puVar2 = uVar11 | 1;
          if (pcVar9 != pcVar1) {
LAB_0043ae00:
            if ((uVar12 < 0x20) ||
               ((pcVar6 < pcVar1 && (pcVar9 < pcVar1 + ((long)pcVar6 - (long)pcVar9))))) {
              pcVar8 = (char *)(pcVar6);
              pcVar5 = (char *)(pcVar9);
            }
            else {
              uVar10 = uVar12 & 0xffffffffffffffe0;
              pcVar8 = (char *)(pcVar6 + 0x10);
              pcVar5 = (char *)(pcVar9 + uVar10);
              pcVar6 = (char *)(pcVar6 + uVar10);
              pcVar9 = (char *)(pcVar9 + 0x10);
              uVar11 = uVar10;
              do {
                pcVar7 = (char *)(pcVar9 + -8);
                uVar13 = *(undefined8 *)(pcVar9 + -0x10);
                uVar15 = *(undefined8 *)(pcVar9 + 8);
                uVar14 = *(undefined8 *)pcVar9;
                uVar11 = uVar11 - 0x20;
                pcVar9 = (char *)(pcVar9 + 0x20);
                *(undefined8 *)(pcVar8 + -8) = *(undefined8 *)pcVar7;
                *(undefined8 *)(pcVar8 + -0x10) = uVar13;
                *(undefined8 *)(pcVar8 + 8) = uVar15;
                *(undefined8 *)pcVar8 = uVar14;
                pcVar8 = (char *)(pcVar8 + 0x20);
              } while (uVar11 != 0);
              pcVar8 = (char *)(pcVar6);
              if (uVar10 == uVar12) goto LAB_0043ae78;
            }
            do {
              pcVar9 = (char *)(pcVar5 + 1);
              pcVar6 = (char *)(pcVar8 + 1);
              *pcVar8 = *pcVar5;
              pcVar8 = (char *)(pcVar6);
              pcVar5 = (char *)(pcVar9);
            } while (pcVar1 != pcVar9);
          }
        }
LAB_0043ae78:
        *pcVar6 = '\0';
        *(ulong **)(((unsigned char *)self) + 0x98) = puVar2 + 3;
      }
      else {
        lift_vector_string_emplace_range((void *)(((unsigned char *)self) + 0x90),local_78,local_80);
      }
    }
  }
  free(__ptr);
LAB_0043ae8c:
  if (*(long *)(lVar3 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CMenuOptionLicense_loadLicenseTexts(0x33ac1cUL, (void *)static_cast<void (*)(CMenuOptionLicense *)>(&CMenuOptionLicense_loadLicenseTexts));
