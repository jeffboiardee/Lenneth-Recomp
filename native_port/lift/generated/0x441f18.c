#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" void FUN_004437ec(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4,
                 undefined8 param_5,undefined8 param_6,undefined8 param_7,undefined8 param_8);
// UpdateSprite @ 0x441f18

/* CChrSlot_UpdateSprite(int, int, int, int, int, int) */

void __thiscall
CChrSlot_UpdateSprite(CChrSlot *self,int param_1,int param_2,int param_3,int param_4,int param_5,int param_6)

{
  bool bVar1;
  ulong uVar2;
  void *pvVar3;
  long lVar4;
  char *pcVar5;
  undefined *puVar6;
  undefined8 uVar7;
  int iVar8;
  int iVar9;
  long lVar10;
  CVPDataBase *this_00;
    alignas(8) unsigned char frame_a8[0x18];
    alignas(8) unsigned char frame_90[0x18];
  char acStack_78 [16];
  long local_68;
  
  lVar4 = tpidr_el0;
  local_68 = *(long *)(lVar4 + 0x28);
  *(int *)(((unsigned char *)self) + 0xa0) = param_1;
  if (param_2 == 0) {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x34) = 0x1;
    CChrSlot_updateDisp(self);
  }
  else {
    *(unsigned char *)((char *)((unsigned char *)self) + 0x34) = 0x0;
    CChrSlot_updateDisp(self);
    puVar6 = (decltype(puVar6))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
    lVar10 = *(long *)(((unsigned char *)self) + 0x18);
    if (lVar10 != 0) {
      this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
      if (this_00 == (CVPDataBase *)0x0) {
        this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 00441f94 to 00441f97 has its CatchHandler @ 0044227c */
        CVPDataBase_CVPDataBase(this_00);
        *(CVPDataBase **)puVar6 = this_00;
      }
      uVar7 = (decltype(uVar7))CVPDataBase_GetCharacterName(this_00,param_2);
      CSprSSBP_StInfoSSAE_SetString((int)lVar10,(char *)0x0,"%s",uVar7);
      uVar7 = *(undefined8 *)(((unsigned char *)self) + 0x18);
      FUN_004437ec(acStack_78,0x10,"%d",param_3);
      lift_string_lift_string(((lift_string *)frame_90),acStack_78);
      pvVar3 = (void *)((ulong)((lift_string *)frame_90) | 1);
      if (((byte)((unsigned char *)frame_90)[0] & 1) != 0) {
        pvVar3 = (*((void **)((char *)frame_90 + 0x10)));
      }
                    /* try { // try from 00442000 to 0044200b has its CatchHandler @ 004422ac */
      CSprSSBP_StInfoSSAE_SetString((int)uVar7,(char *)0x1,pvVar3);
      if (((byte)((unsigned char *)frame_90)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_90 + 0x10))));
      }
      CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x18),0,false);
      FUN_004437ec(acStack_78,0x10,"%d",param_4);
      lift_string_lift_string(((lift_string *)frame_90),acStack_78);
                    /* try { // try from 00442050 to 00442063 has its CatchHandler @ 004422c0 */
      lift_string_append(((lift_string *)frame_90),"/",1);
                    /* try { // try from 00442064 to 00442087 has its CatchHandler @ 004422bc */
      FUN_004437ec(acStack_78,0x10,"%d",param_5);
      lift_string_lift_string(((lift_string *)frame_a8),acStack_78);
      uVar2 = (ulong)((byte)((unsigned char *)frame_a8)[0] >> 1);
      pcVar5 = (char *)((ulong)((lift_string *)frame_a8) | 1);
      if (((byte)((unsigned char *)frame_a8)[0] & 1) != 0) {
        uVar2 = (*((ulong *)((char *)frame_a8 + 0x8)));
        pcVar5 = (*((char **)((char *)frame_a8 + 0x10)));
      }
                    /* try { // try from 004420a8 to 004420af has its CatchHandler @ 0044228c */
      lift_string_append(((lift_string *)frame_90),pcVar5,uVar2);
      if (((byte)((unsigned char *)frame_a8)[0] & 1) != 0) {
        lift_delete((*((char **)((char *)frame_a8 + 0x10))));
      }
      pvVar3 = (void *)((ulong)((lift_string *)frame_90) | 1);
      if (((byte)((unsigned char *)frame_90)[0] & 1) != 0) {
        pvVar3 = (*((void **)((char *)frame_90 + 0x10)));
      }
                    /* try { // try from 004420d4 to 004420f3 has its CatchHandler @ 004422c0 */
      CSprSSBP_StInfoSSAE_SetString((int)*(undefined8 *)(((unsigned char *)self) + 0x18),(char *)0x2,pvVar3);
      if (param_4 < 1) {
                    /* try { // try from 00442230 to 00442273 has its CatchHandler @ 004422c0 */
        CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x18),1,false);
        FLabel_setColorOneShot(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x18) + 0x978),1,0xa7,0x1e,0x1b);
        FLabel_setShadowColorOneShot(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x18) + 0x978),1,0xe4,0xae,0x7e)
        ;
      }
      else {
        CSprSSBP_StInfoSSAE_ChangeAnime(*(StInfoSSAE **)(((unsigned char *)self) + 0x18),0,false);
      }
      if (param_6 < param_5) {
        iVar9 = 3;
        if (9 < param_4) {
          do {
            iVar9 = iVar9 + 1;
            bVar1 = 99 < (uint)param_4;
            param_4 = (uint)param_4 / 10;
          } while (bVar1);
        }
        iVar8 = 1;
        if (9 < param_5) {
          do {
            iVar8 = iVar8 + 1;
            bVar1 = 99 < (uint)param_5;
            param_5 = (uint)param_5 / 10;
          } while (bVar1);
        }
        do {
                    /* try { // try from 0044215c to 0044218b has its CatchHandler @ 004422c4 */
          FLabel_setColorOneShot(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x18) + 0x978),iVar9,5,0x65,6);
          FLabel_setShadowColorOneShot(*(FLabel **)(*(long *)(((unsigned char *)self) + 0x18) + 0x978),iVar9,0x8b,0xcc,0x8b);
          iVar8 = iVar8 + -1;
          iVar9 = iVar9 + 1;
        } while (iVar8 != 0);
      }
                    /* try { // try from 004421d0 to 004421db has its CatchHandler @ 00442288 */
      CSprSSBP_StInfoSSAE_SetOffsetUV(*(StInfoSSAE **)(((unsigned char *)self) + 0x18),"camp_btn_chara",
                 (float)(int)*(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(param_2 * 2 + -2) * 4),
                 (float)(int)*(float *)((*(unsigned char **)&PTR_g_pCharaUV_00bc5f40) + (long)(param_2 * 2 + -1) * 4));
      if (((byte)((unsigned char *)frame_90)[0] & 1) != 0) {
        lift_delete((*((void **)((char *)frame_90 + 0x10))));
      }
    }
  }
  if (*(long *)(lVar4 + 0x28) != local_68) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


static lift_fn_register lift_reg_CChrSlot_UpdateSprite(0x341f18UL, (void *)static_cast<void (*)(CChrSlot *, int, int, int, int, int, int)>(&CChrSlot_UpdateSprite));
