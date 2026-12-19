#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// init @ 0x60a6c0

/* Battle_movie_battle_initvars_init() */

extern "C" void Battle_movie_battle_initvars_init(void)

{
  undefined *puVar1;
  CMovie *self;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_instance_00bc5180, 0, 8);
  self = (CMovie *)(*(CMovie **)lift_load(&PTR_s_instance_00bc5180, 0, 8));
  if (self != (CMovie *)0x0) {
    Battle_CMovie_dtor(self);
    lift_delete(self);
  }
  *(undefined8 *)puVar1 = 0;
  return;
}


static lift_fn_register lift_reg_Battle_movie_battle_initvars_init(0x50a6c0UL, (void *)static_cast<void (*)()>(&Battle_movie_battle_initvars_init));
