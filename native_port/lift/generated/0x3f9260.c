#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x3f9260

/* fine_lib_Lib_PurchaseManager_init() */

void __thiscall fine_lib_Lib_PurchaseManager_init(Lib_PurchaseManager *self)

{
  *(undefined4 *)(((unsigned char *)self) + 8) = 0;
  *(undefined4 *)self = 0;
  ((unsigned char *)self)[4] = (unsigned char)0x0;
  lift_string_assign((lift_string *)
         (((unsigned char *)self) + 0x28),"",0);
  lift_string_assign((lift_string *)
         (((unsigned char *)self) + 0x40),"",0);
  lift_string_assign((lift_string *)
         (((unsigned char *)self) + 0x10),"",0);
  *(undefined8 *)(((unsigned char *)self) + 0x58) = 0;
  lift_string_assign((lift_string *)
         (((unsigned char *)self) + 0x78),"",0);
  *(undefined8 *)(((unsigned char *)self) + 0x98) = 0;
  *(unsigned char *)((char *)((unsigned char *)self) + 0x90) = 0x0;
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_PurchaseManager_init(0x2f9260UL, (void *)static_cast<void (*)(Lib_PurchaseManager *)>(&fine_lib_Lib_PurchaseManager_init));
