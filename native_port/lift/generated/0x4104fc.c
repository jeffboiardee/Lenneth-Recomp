#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init_by_array @ 0x4104fc

/* CMersenneTwister_init_by_array(unsigned long*, int) */

void __thiscall CMersenneTwister_init_by_array(CMersenneTwister *self,ulong *param_1,int param_2)

{
  long *plVar1;
  uint uVar2;
  ulong *puVar3;
  int iVar4;
  int iVar5;
  ulong uVar6;
  ulong uVar7;
  
  **(undefined8 **)(((unsigned char *)self) + 0x20) = 0x12bd6aa;
  iVar5 = *(int *)self;
  *(undefined4 *)(((unsigned char *)self) + 0x38) = 1;
  if (1 < iVar5) {
    iVar4 = 1;
    do {
      plVar1 = (long *)(*(long *)(((unsigned char *)self) + 0x20) + (long)iVar4 * 8);
      uVar6 = plVar1[-1];
      *plVar1 = (long)iVar4 + (uVar6 ^ uVar6 >> 0x1e) * 0x6c078965;
      *(ulong *)(*(long *)(((unsigned char *)self) + 0x20) + (long)*(int *)(((unsigned char *)self) + 0x38) * 8) =
           (ulong)*(uint *)(*(long *)(((unsigned char *)self) + 0x20) + (long)*(int *)(((unsigned char *)self) + 0x38) * 8);
      iVar5 = *(int *)self;
      iVar4 = *(int *)(((unsigned char *)self) + 0x38) + 1;
      *(int *)(((unsigned char *)self) + 0x38) = iVar4;
    } while (iVar4 < iVar5);
  }
  iVar4 = iVar5;
  if (iVar5 <= param_2) {
    iVar4 = param_2;
  }
  if (iVar4 == 0) {
    uVar6 = 1;
  }
  else {
    iVar5 = 0;
    uVar6 = 1;
    do {
      uVar7 = -(uVar6 >> 0x1f) & 0xfffffff800000000 | uVar6 << 3;
      uVar2 = (int)uVar6 + 1;
      uVar6 = (ulong)uVar2;
      puVar3 = (ulong *)(*(long *)(((unsigned char *)self) + 0x20) + uVar7);
      *puVar3 = param_1[iVar5] + (long)iVar5 +
                ((puVar3[-1] ^ puVar3[-1] >> 0x1e) * 0x19660d ^ *puVar3);
      iVar5 = iVar5 + 1;
      *(ulong *)(*(long *)(((unsigned char *)self) + 0x20) + uVar7) = (ulong)*(uint *)(*(long *)(((unsigned char *)self) + 0x20) + uVar7);
      if (*(int *)self <= (int)uVar2) {
        **(undefined8 **)(((unsigned char *)self) + 0x20) = (*(undefined8 **)(((unsigned char *)self) + 0x20))[*(int *)((unsigned char *)self) + -1];
        uVar6 = 1;
      }
      if (param_2 <= iVar5) {
        iVar5 = 0;
      }
      iVar4 = iVar4 + -1;
    } while (iVar4 != 0);
    iVar5 = *(int *)self;
  }
  while (iVar5 = iVar5 + -1, iVar5 != 0) {
    uVar7 = -(uVar6 >> 0x1f) & 0xfffffff800000000 | uVar6 << 3;
    iVar4 = (int)uVar6;
    uVar2 = iVar4 + 1;
    uVar6 = (ulong)uVar2;
    puVar3 = (ulong *)(*(long *)(((unsigned char *)self) + 0x20) + uVar7);
    *puVar3 = ((puVar3[-1] ^ puVar3[-1] >> 0x1e) * 0x5d588b65 ^ *puVar3) - (long)iVar4;
    *(ulong *)(*(long *)(((unsigned char *)self) + 0x20) + uVar7) = (ulong)*(uint *)(*(long *)(((unsigned char *)self) + 0x20) + uVar7);
    if (*(int *)self <= (int)uVar2) {
      **(undefined8 **)(((unsigned char *)self) + 0x20) = (*(undefined8 **)(((unsigned char *)self) + 0x20))[*(int *)((unsigned char *)self) + -1];
      uVar6 = 1;
    }
  }
  **(undefined8 **)(((unsigned char *)self) + 0x20) = 0x80000000;
  return;
}


static lift_fn_register lift_reg_CMersenneTwister_init_by_array(0x3104fcUL, (void *)static_cast<void (*)(CMersenneTwister *, ulong *, int)>(&CMersenneTwister_init_by_array));
