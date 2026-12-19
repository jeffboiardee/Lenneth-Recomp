#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// GetMultiTouchPosition @ 0x3e80e8

/* CCursor_GetMultiTouchPosition(int, int*, int*) */

void CCursor_GetMultiTouchPosition(int param_1,int *param_2,int *param_3)

{
  undefined *puVar1;
  undefined2 *puVar2;
  int *piVar3;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc1f68, 0, 8);
  puVar2 = (undefined2 *)(*(undefined2 **)lift_load(&PTR_s_pInstance_00bc1f68, 0, 8));
  if (puVar2 == (undefined2 *)0x0) {
    puVar2 = (undefined2 *)(lift_new(0x74));
    *puVar2 = 0;
    *(undefined1 *)(puVar2 + 1) = 0;
    *(undefined1 *)(puVar2 + 0x38) = 0;
    *(undefined8 *)(puVar2 + 2) = 0;
    *(undefined8 *)((long)puVar2 + 9) = 0;
    *(undefined8 *)(puVar2 + 0xe) = 0;
    *(undefined8 *)(puVar2 + 10) = 0;
    *(undefined8 *)(puVar2 + 0x16) = 0;
    *(undefined8 *)(puVar2 + 0x12) = 0;
    *(undefined8 *)(puVar2 + 0x1e) = 0;
    *(undefined8 *)(puVar2 + 0x1a) = 0;
    *(undefined8 *)((long)puVar2 + 0x47) = 0;
    *(undefined8 *)((long)puVar2 + 0x3f) = 0;
    *(undefined8 *)(puVar2 + 0x2c) = 0;
    *(undefined8 *)(puVar2 + 0x28) = 0;
    *(undefined8 *)(puVar2 + 0x34) = 0;
    *(undefined8 *)(puVar2 + 0x30) = 0;
    *(undefined2 **)puVar1 = puVar2;
  }
  if (param_1 < *(int *)(puVar2 + 10)) {
    *param_2 = *(int *)(puVar2 + (long)param_1 * 2 + 0xc);
    puVar2 = (undefined2 *)(*(undefined2 **)puVar1);
    if (puVar2 == (undefined2 *)0x0) {
      puVar2 = (undefined2 *)(lift_new(0x74));
      *puVar2 = 0;
      *(undefined1 *)(puVar2 + 1) = 0;
      *(undefined1 *)(puVar2 + 0x38) = 0;
      *(undefined8 *)(puVar2 + 2) = 0;
      *(undefined8 *)((long)puVar2 + 9) = 0;
      *(undefined8 *)(puVar2 + 0xe) = 0;
      *(undefined8 *)(puVar2 + 10) = 0;
      *(undefined8 *)(puVar2 + 0x16) = 0;
      *(undefined8 *)(puVar2 + 0x12) = 0;
      *(undefined8 *)(puVar2 + 0x1e) = 0;
      *(undefined8 *)(puVar2 + 0x1a) = 0;
      *(undefined8 *)((long)puVar2 + 0x47) = 0;
      *(undefined8 *)((long)puVar2 + 0x3f) = 0;
      *(undefined8 *)(puVar2 + 0x2c) = 0;
      *(undefined8 *)(puVar2 + 0x28) = 0;
      *(undefined8 *)(puVar2 + 0x34) = 0;
      *(undefined8 *)(puVar2 + 0x30) = 0;
      *(undefined2 **)puVar1 = puVar2;
    }
    piVar3 = (int *)(puVar2 + (long)param_1 * 2 + 0x16);
  }
  else {
    *param_2 = *(int *)(puVar2 + 4);
    puVar2 = (undefined2 *)(*(undefined2 **)puVar1);
    if (puVar2 == (undefined2 *)0x0) {
      puVar2 = (undefined2 *)(lift_new(0x74));
      *puVar2 = 0;
      *(undefined1 *)(puVar2 + 1) = 0;
      *(undefined1 *)(puVar2 + 0x38) = 0;
      *(undefined8 *)(puVar2 + 2) = 0;
      *(undefined8 *)((long)puVar2 + 9) = 0;
      *(undefined8 *)(puVar2 + 0xe) = 0;
      *(undefined8 *)(puVar2 + 10) = 0;
      *(undefined8 *)(puVar2 + 0x16) = 0;
      *(undefined8 *)(puVar2 + 0x12) = 0;
      *(undefined8 *)(puVar2 + 0x1e) = 0;
      *(undefined8 *)(puVar2 + 0x1a) = 0;
      *(undefined8 *)((long)puVar2 + 0x47) = 0;
      *(undefined8 *)((long)puVar2 + 0x3f) = 0;
      *(undefined8 *)(puVar2 + 0x2c) = 0;
      *(undefined8 *)(puVar2 + 0x28) = 0;
      *(undefined8 *)(puVar2 + 0x34) = 0;
      *(undefined8 *)(puVar2 + 0x30) = 0;
      *(undefined2 **)puVar1 = puVar2;
    }
    piVar3 = (int *)(puVar2 + 6);
  }
  *param_3 = *piVar3;
  return;
}


static lift_fn_register lift_reg_CCursor_GetMultiTouchPosition(0x2e80e8UL, (void *)static_cast<void (*)(int, int *, int *)>(&CCursor_GetMultiTouchPosition));
