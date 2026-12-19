#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// TitleMainInit @ 0x6e8c64

/* Title_TitleMainInit() */

void __thiscall Title_TitleMainInit(Title *self)

{
  undefined *puVar1;
  undefined *puVar2;
  undefined8 *puVar3;
  
  xpLibgpu_ResetGraph(1);
  puVar1 = (decltype(puVar1))lift_load(&PTR_DemoCount_00bc44f8, 0, 8);
  *(undefined4 *)lift_load(&PTR_g_screen_height_00bc2198, 0, 8) = 0xe0;
  *(undefined4 *)puVar1 = 0;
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
  puVar3 = (undefined8 *)Title_GetActionBuffer();
  puVar2 = (decltype(puVar2))lift_load(&PTR_TitleOut_00bc5e18, 0, 8);
  *(undefined1 *)((long)puVar3 + 0x52) = 0;
  *puVar3 = (undefined8)(puVar2);
  *(uint *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) = *(uint *)lift_load(&PTR_AllFlag1_00bc2158, 0, 8) | 0x2000;
  xpLibgpu_VSync(0);
  xpLibgpu_PutDispDrawEnv((VPSP_DISP_DRAW_ENV *)puVar1);
  return;
}


static lift_fn_register lift_reg_Title_TitleMainInit(0x5e8c64UL, (void *)static_cast<void (*)(Title *)>(&Title_TitleMainInit));
