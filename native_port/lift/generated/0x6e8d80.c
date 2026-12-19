#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// InitTitleFldDB @ 0x6e8d80

/* Title_InitTitleFldDB() */

extern "C" void Title_InitTitleFldDB(void)

{
  undefined *puVar1;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_FldDB_00bc4348, 0, 8);
  FSetDefDrawEnv((DRAWENV *)((*(unsigned char **)&PTR_FldDB_00bc4348) + 0x18),0,0,0x18a,0xe0);
  FSetDefDispEnv((DISPENV *)puVar1,0,0,0x18a,0xe0);
  *(undefined2 *)(puVar1 + 0x2e) = 1;
  *(undefined4 *)(puVar1 + 0x30) = 1;
  *(undefined8 *)(puVar1 + 200) = *(undefined8 *)(puVar1 + 0x48);
  *(undefined8 *)(puVar1 + 0xc0) = *(undefined8 *)(puVar1 + 0x40);
  *(undefined8 *)(puVar1 + 0xd8) = *(undefined8 *)(puVar1 + 0x58);
  *(undefined8 *)(puVar1 + 0xd0) = *(undefined8 *)(puVar1 + 0x50);
  *(undefined8 *)(puVar1 + 0xe8) = *(undefined8 *)(puVar1 + 0x68);
  *(undefined8 *)(puVar1 + 0xe0) = *(undefined8 *)(puVar1 + 0x60);
  *(undefined8 *)(puVar1 + 0xf8) = *(undefined8 *)(puVar1 + 0x78);
  *(undefined8 *)(puVar1 + 0xf0) = *(undefined8 *)(puVar1 + 0x70);
  *(undefined8 *)(puVar1 + 0x88) = *(undefined8 *)(puVar1 + 8);
  *(undefined8 *)(puVar1 + 0x80) = *(undefined8 *)puVar1;
  *(undefined8 *)(puVar1 + 0x98) = *(undefined8 *)(puVar1 + 0x18);
  *(undefined8 *)(puVar1 + 0x90) = *(undefined8 *)(puVar1 + 0x10);
  *(undefined8 *)(puVar1 + 0xa8) = *(undefined8 *)(puVar1 + 0x28);
  *(undefined8 *)(puVar1 + 0xa0) = *(undefined8 *)(puVar1 + 0x20);
  *(undefined8 *)(puVar1 + 0xb8) = *(undefined8 *)(puVar1 + 0x38);
  *(undefined8 *)(puVar1 + 0xb0) = *(undefined8 *)(puVar1 + 0x30);
  FSetDefDrawEnv((DRAWENV *)(puVar1 + 0x98),0,0xe0,0x18a,0xe0);
  puVar1[0xae] = puVar1[0x2e];
  *(undefined2 *)(puVar1 + 0xaf) = *(undefined2 *)(puVar1 + 0x2f);
  FSetDefDispEnv((DISPENV *)(puVar1 + 0x80),0,0,0x18a,0xe0);
  Title_vppspTitleSetDefaultRect();
  return;
}


static lift_fn_register lift_reg_Title_InitTitleFldDB(0x5e8d80UL, (void *)static_cast<void (*)()>(&Title_InitTitleFldDB));
