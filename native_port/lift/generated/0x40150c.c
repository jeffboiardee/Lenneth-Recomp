#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// Login @ 0x40150c

/* fine_lib_Lib_GameCenterManager_Login() */

void fine_lib_Lib_GameCenterManager_Login(void)

{
  lift_icall((void *)&PTR_GooglePlayGamesSignIn_00bbce38);
  return;
}


static lift_fn_register lift_reg_fine_lib_Lib_GameCenterManager_Login(0x30150cUL, (void *)static_cast<void (*)()>(&fine_lib_Lib_GameCenterManager_Login));
