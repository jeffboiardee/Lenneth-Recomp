#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// etc1_pkm_is_valid @ 0x868310

extern "C" bool etc1_pkm_is_valid(void *param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  bool bVar5;
  int iVar6;
  
  iVar6 = memcmp(param_1,"PKM 10",6);
  if (iVar6 == 0) {
    uVar1 = (uint)CONCAT11(*(undefined1 *)((long)param_1 + 10),*(undefined1 *)((long)param_1 + 0xb))
    ;
    uVar2 = (uint)CONCAT11(*(undefined1 *)((long)param_1 + 0xe),*(undefined1 *)((long)param_1 + 0xf)
                          );
    bVar5 = false;
    if ((uVar2 <= uVar1) &&
       (CONCAT11(*(undefined1 *)((long)param_1 + 6),*(undefined1 *)((long)param_1 + 7)) == 0)) {
      uVar3 = (uint)CONCAT11(*(undefined1 *)((long)param_1 + 8),*(undefined1 *)((long)param_1 + 9));
      uVar4 = (uint)CONCAT11(*(undefined1 *)((long)param_1 + 0xc),
                             *(undefined1 *)((long)param_1 + 0xd));
      if ((uVar4 <= uVar3) && (uVar3 - uVar4 < 4)) {
        bVar5 = uVar1 - uVar2 < 4;
      }
    }
  }
  else {
    bVar5 = false;
  }
  return bVar5;
}


static lift_fn_register lift_reg_etc1_pkm_is_valid(0x768310UL, (void *)static_cast<bool (*)(void *)>(&etc1_pkm_is_valid));
