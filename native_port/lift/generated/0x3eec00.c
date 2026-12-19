#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// IsRepeat @ 0x3eec00

/* CJoyPad_IsRepeat(int) */

uint CJoyPad_IsRepeat(int param_1)

{
  uint uVar1;
  uint *puVar2;
  
  puVar2 = (uint *)(*(uint **)lift_load(&PTR_s_pInstance_00bbfe18, 0, 8));
  if ((-1 < param_1) ||
     (((((((0x12 < *puVar2 || (uVar1 = 1, (1 << (ulong)(*puVar2 & 0x1f) & 0x41002U) == 0)) &&
          ((0x12 < (void *)puVar2[1] || (uVar1 = 1, (1 << (ulong)(puVar2[1] & 0x1f) & 0x41002U) == 0)))) &&
         ((0x12 < (void *)puVar2[2] || (uVar1 = 1, (1 << (ulong)(puVar2[2] & 0x1f) & 0x41002U) == 0)))) &&
        (((0x12 < (void *)puVar2[3] || (uVar1 = 1, (1 << (ulong)(puVar2[3] & 0x1f) & 0x41002U) == 0)) &&
         (((0x12 < (void *)puVar2[4] || (uVar1 = 1, (1 << (ulong)(puVar2[4] & 0x1f) & 0x41002U) == 0)) &&
          ((0x12 < (void *)puVar2[5] || (uVar1 = 1, (1 << (ulong)(puVar2[5] & 0x1f) & 0x41002U) == 0))))))))
       && (((0x12 < (void *)puVar2[6] || (uVar1 = 1, (1 << (ulong)(puVar2[6] & 0x1f) & 0x41002U) == 0)) &&
           ((0x12 < (void *)puVar2[7] || (uVar1 = 1, (1 << (ulong)(puVar2[7] & 0x1f) & 0x41002U) == 0))))))
      && (((((0x12 < (void *)puVar2[8] || (uVar1 = 1, (1 << (ulong)(puVar2[8] & 0x1f) & 0x41002U) == 0)) &&
            ((0x12 < (void *)puVar2[9] || (uVar1 = 1, (1 << (ulong)(puVar2[9] & 0x1f) & 0x41002U) == 0))))
           && (((0x12 < (void *)puVar2[10] || (uVar1 = 1, (1 << (ulong)(puVar2[10] & 0x1f) & 0x41002U) == 0)
                ) && ((0x12 < (void *)puVar2[0xb] ||
                      (uVar1 = 1, (1 << (ulong)(puVar2[0xb] & 0x1f) & 0x41002U) == 0)))))) &&
          ((((0x12 < (void *)puVar2[0xc] || (uVar1 = 1, (1 << (ulong)(puVar2[0xc] & 0x1f) & 0x41002U) == 0))
            && ((0x12 < (void *)puVar2[0xd] ||
                (uVar1 = 1, (1 << (ulong)(puVar2[0xd] & 0x1f) & 0x41002U) == 0)))) &&
           ((0x12 < (void *)puVar2[0xe] || (uVar1 = 1, (1 << (ulong)(puVar2[0xe] & 0x1f) & 0x41002U) == 0)))
           ))))))) {
    if (puVar2[param_1] - 1 < 0x12) {
      return 0x20801U >> (ulong)(puVar2[param_1] - 1 & 0x1f) & 1;
    }
    uVar1 = 0;
  }
  return uVar1;
}


static lift_fn_register lift_reg_CJoyPad_IsRepeat(0x2eec00UL, (void *)static_cast<uint (*)(int)>(&CJoyPad_IsRepeat));
