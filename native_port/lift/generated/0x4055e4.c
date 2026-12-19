#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// ~Player @ 0x4055e4

/* ss_Player_dtor() */

void __thiscall ss_Player_dtor(Player *self)

{
  undefined *puVar1;
  Player *pPVar2;
  Player *pPVar3;
  code *pcVar4;
  undefined8 *puVar5;
  
  puVar1 = (*(unsigned char **)&PTR_vtable_00bbfcd8) + 0x648;
  *(undefined **)self = (*(unsigned char **)&PTR_vtable_00bbfcd8) + 0x10;
  *(undefined **)(((unsigned char *)self) + 0x2c0) = puVar1;
                    /* try { // try from 00405610 to 00405627 has its CatchHandler @ 004057b4 */
  cocos2d_Node_unscheduleUpdate((Node *)self);
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x290), self,1);
  puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x520));
  pPVar2 = (Player *)(((unsigned char *)self) + 0x520);
  if (puVar5 != *(undefined8 **)(((unsigned char *)self) + 0x528)) {
    do {
                    /* try { // try from 00405640 to 00405643 has its CatchHandler @ 004057d0 */
      cocos2d_Ref_release((Ref *)*puVar5);
      puVar5 = (undefined8 *)(puVar5 + 1);
    } while (puVar5 != *(undefined8 **)(((unsigned char *)self) + 0x528));
    puVar5 = (undefined8 *)(*(undefined8 **)pPVar2);
  }
  *(undefined8 **)(((unsigned char *)self) + 0x528) = puVar5;
                    /* try { // try from 00405664 to 0040566f has its CatchHandler @ 004057b4 */
  lift_icall((void *)(*(long *)((unsigned char *)self) + 0x290), self,1);
  puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x520));
  if (puVar5 != *(undefined8 **)(((unsigned char *)self) + 0x528)) {
    do {
                    /* try { // try from 00405684 to 00405687 has its CatchHandler @ 004057cc */
      cocos2d_Ref_release((Ref *)*puVar5);
      puVar5 = (undefined8 *)(puVar5 + 1);
    } while (puVar5 != *(undefined8 **)(((unsigned char *)self) + 0x528));
    puVar5 = (undefined8 *)(*(undefined8 **)pPVar2);
  }
  *(undefined8 **)(((unsigned char *)self) + 0x528) = puVar5;
  if (*(Ref **)(((unsigned char *)self) + 0x4d8) != (Ref *)0x0) {
                    /* try { // try from 004056a8 to 004056ab has its CatchHandler @ 004057b4 */
    cocos2d_Ref_release(*(Ref **)(((unsigned char *)self) + 0x4d8));
    *(undefined8 *)(((unsigned char *)self) + 0x4d8) = 0;
  }
  pPVar3 = (Player *)(*(Player **)(((unsigned char *)self) + 0x1890));
  if ((void *)(((unsigned char *)self) + 0x1870) == (void *)pPVar3) {
    pcVar4 = (code *)(*(void **)(*(long *)((unsigned char *)pPVar3) + 0x20));
LAB_004056dc:
    lift_fcall((unsigned long)((unsigned long)pcVar4));
  }
  else if (pPVar3 != (Player *)0x0) {
    pcVar4 = (code *)(*(void **)(*(long *)((unsigned char *)pPVar3) + 0x28));
    goto LAB_004056dc;
  }
  pPVar3 = (Player *)(*(Player **)(((unsigned char *)self) + 0x1860));
  if ((void *)(((unsigned char *)self) + 0x1840) == (void *)pPVar3) {
    pcVar4 = (code *)(*(void **)(*(long *)((unsigned char *)pPVar3) + 0x20));
LAB_0040570c:
    lift_fcall((unsigned long)((unsigned long)pcVar4));
  }
  else if (pPVar3 != (Player *)0x0) {
    pcVar4 = (code *)(*(void **)(*(long *)((unsigned char *)pPVar3) + 0x28));
    goto LAB_0040570c;
  }
  pPVar3 = (Player *)(*(Player **)(((unsigned char *)self) + 0x17f0));
  if ((void *)(((unsigned char *)self) + 0x17d0) == (void *)pPVar3) {
    pcVar4 = (code *)(*(void **)(*(long *)((unsigned char *)pPVar3) + 0x20));
  }
  else {
    if (pPVar3 == (Player *)0x0) goto LAB_00405740;
    pcVar4 = (code *)(*(void **)(*(long *)((unsigned char *)pPVar3) + 0x28));
  }
  lift_fcall((unsigned long)((unsigned long)pcVar4));
LAB_00405740:
  puVar5 = (undefined8 *)(*(undefined8 **)(((unsigned char *)self) + 0x520));
  if (puVar5 != *(undefined8 **)(((unsigned char *)self) + 0x528)) {
    do {
                    /* try { // try from 00405754 to 00405757 has its CatchHandler @ 004057b8 */
      cocos2d_Ref_release((Ref *)*puVar5);
      puVar5 = (undefined8 *)(puVar5 + 1);
    } while (puVar5 != *(undefined8 **)(((unsigned char *)self) + 0x528));
    puVar5 = (undefined8 *)(*(undefined8 **)pPVar2);
  }
  *(undefined8 **)(((unsigned char *)self) + 0x528) = puVar5;
  if (puVar5 != (undefined8 *)0x0) {
    *(undefined8 **)(((unsigned char *)self) + 0x528) = puVar5;
    lift_delete(puVar5);
  }
  if ((((unsigned char *)self)[0x500] & 1) != 0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x510));
  }
  if ((((unsigned char *)self)[0x4e8] & 1) != 0) {
    lift_delete(*(void **)(((unsigned char *)self) + 0x4f8));
  }
  cocos2d_Sprite_dtor((Sprite *)self);
  return;
}


static lift_fn_register lift_reg_ss_Player_dtor(0x3055e4UL, (void *)static_cast<void (*)(Player *)>(&ss_Player_dtor));
