#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// SetCheatEnableUpdate @ 0x4366d8

/* WARNING: Removing unreachable block (ram,0x0043670c) */
/* WARNING: Removing unreachable block (ram,0x00436730) */
/* WARNING: Removing unreachable block (ram,0x00436814) */
/* WARNING: Removing unreachable block (ram,0x00436824) */
/* WARNING: Removing unreachable block (ram,0x00436838) */
/* WARNING: Removing unreachable block (ram,0x00436740) */
/* CMenuDLC_SetCheatEnableUpdate() */

void __thiscall CMenuDLC_SetCheatEnableUpdate(CMenuDLC *self)

{
                    /* WARNING: Could not recover jumptable at 0x00436758. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  lift_fcall((unsigned long)((&UNK_00436710 + *(ulong *)DAT_009dde3f * 4)));
  return;
}


static lift_fn_register lift_reg_CMenuDLC_SetCheatEnableUpdate(0x3366d8UL, (void *)static_cast<void (*)(CMenuDLC *)>(&CMenuDLC_SetCheatEnableUpdate));
