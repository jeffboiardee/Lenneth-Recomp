#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCharaInfo @ 0x462160

/* CampDataBaseManager_getCharaInfo(int) */

CampDataBaseManager * __thiscall
CampDataBaseManager_getCharaInfo(CampDataBaseManager *self,int param_1)

{
  undefined *puVar1;
  undefined8 *in_x8;
  long lVar2;
  CVPDataBase *this_00;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  
  puVar1 = (decltype(puVar1))lift_load(&PTR_s_pInstance_00bc0c98, 0, 8);
  this_00 = (CVPDataBase *)(*(CVPDataBase **)lift_load(&PTR_s_pInstance_00bc0c98, 0, 8));
  if (this_00 == (CVPDataBase *)0x0) {
    this_00 = (CVPDataBase *)(lift_new(0xa68));
                    /* try { // try from 0046220c to 0046220f has its CatchHandler @ 00462250 */
    self = (CampDataBaseManager *)CVPDataBase_CVPDataBase(this_00);
    *(CVPDataBase **)puVar1 = this_00;
    lVar2 = *(long *)(((unsigned char *)this_00) + 0x30);
  }
  else {
    lVar2 = *(long *)(((unsigned char *)this_00) + 0x30);
  }
  if (lVar2 == 0) {
    *(undefined8 *)((long)in_x8 + 0xe4) = 0;
    *(undefined8 *)((long)in_x8 + 0xdc) = 0;
    in_x8[0x19] = (undefined8)(0);
    in_x8[0x18] = (undefined8)(0);
    in_x8[0x1b] = (undefined8)(0);
    in_x8[0x1a] = (undefined8)(0);
    in_x8[0x15] = (undefined8)(0);
    in_x8[0x14] = (undefined8)(0);
    in_x8[0x17] = (undefined8)(0);
    in_x8[0x16] = (undefined8)(0);
    in_x8[0x11] = (undefined8)(0);
    in_x8[0x10] = (undefined8)(0);
    in_x8[0x13] = (undefined8)(0);
    in_x8[0x12] = (undefined8)(0);
    in_x8[0xd] = (undefined8)(0);
    in_x8[0xc] = (undefined8)(0);
    in_x8[0xf] = (undefined8)(0);
    in_x8[0xe] = (undefined8)(0);
    in_x8[9] = (undefined8)(0);
    in_x8[8] = (undefined8)(0);
    in_x8[0xb] = (undefined8)(0);
    in_x8[10] = (undefined8)(0);
    in_x8[5] = (undefined8)(0);
    in_x8[4] = (undefined8)(0);
    in_x8[7] = (undefined8)(0);
    in_x8[6] = (undefined8)(0);
    in_x8[1] = (undefined8)(0);
    *in_x8 = (undefined8)(0);
    in_x8[3] = (undefined8)(0);
    in_x8[2] = (undefined8)(0);
  }
  else {
    lVar2 = *(long *)(((unsigned char *)this_00) + 0x30) + (long)param_1 * 0xec;
    uVar4 = *(undefined8 *)(lVar2 + -0xc4);
    uVar3 = *(undefined8 *)(lVar2 + -0xcc);
    uVar5 = *(undefined8 *)(lVar2 + -0xec);
    uVar7 = *(undefined8 *)(lVar2 + -0xd4);
    uVar6 = *(undefined8 *)(lVar2 + -0xdc);
    in_x8[1] = (undefined8)(*(undefined8 *)(lVar2 + -0xe4));
    *in_x8 = (undefined8)(uVar5);
    in_x8[3] = (undefined8)(uVar7);
    in_x8[2] = (undefined8)(uVar6);
    in_x8[5] = (undefined8)(uVar4);
    in_x8[4] = (undefined8)(uVar3);
    uVar3 = *(undefined8 *)(lVar2 + -0x9c);
    uVar5 = *(undefined8 *)(lVar2 + -0x84);
    uVar4 = *(undefined8 *)(lVar2 + -0x8c);
    uVar7 = *(undefined8 *)(lVar2 + -0xb4);
    uVar6 = *(undefined8 *)(lVar2 + -0xbc);
    uVar9 = *(undefined8 *)(lVar2 + -0xa4);
    uVar8 = *(undefined8 *)(lVar2 + -0xac);
    in_x8[0xb] = (undefined8)(*(undefined8 *)(lVar2 + -0x94));
    in_x8[10] = (undefined8)(uVar3);
    in_x8[0xd] = (undefined8)(uVar5);
    in_x8[0xc] = (undefined8)(uVar4);
    in_x8[7] = (undefined8)(uVar7);
    in_x8[6] = (undefined8)(uVar6);
    in_x8[9] = (undefined8)(uVar9);
    in_x8[8] = (undefined8)(uVar8);
    uVar3 = *(undefined8 *)(lVar2 + -0x5c);
    uVar5 = *(undefined8 *)(lVar2 + -0x44);
    uVar4 = *(undefined8 *)(lVar2 + -0x4c);
    uVar7 = *(undefined8 *)(lVar2 + -0x74);
    uVar6 = *(undefined8 *)(lVar2 + -0x7c);
    uVar9 = *(undefined8 *)(lVar2 + -100);
    uVar8 = *(undefined8 *)(lVar2 + -0x6c);
    in_x8[0x13] = (undefined8)(*(undefined8 *)(lVar2 + -0x54));
    in_x8[0x12] = (undefined8)(uVar3);
    in_x8[0x15] = (undefined8)(uVar5);
    in_x8[0x14] = (undefined8)(uVar4);
    in_x8[0xf] = (undefined8)(uVar7);
    in_x8[0xe] = (undefined8)(uVar6);
    in_x8[0x11] = (undefined8)(uVar9);
    in_x8[0x10] = (undefined8)(uVar8);
    uVar3 = *(undefined8 *)(lVar2 + -0x10);
    uVar5 = *(undefined8 *)(lVar2 + -0x14);
    uVar4 = *(undefined8 *)(lVar2 + -0x1c);
    uVar7 = *(undefined8 *)(lVar2 + -0x34);
    uVar6 = *(undefined8 *)(lVar2 + -0x3c);
    uVar9 = *(undefined8 *)(lVar2 + -0x24);
    uVar8 = *(undefined8 *)(lVar2 + -0x2c);
    *(undefined8 *)((long)in_x8 + 0xe4) = *(undefined8 *)(lVar2 + -8);
    *(undefined8 *)((long)in_x8 + 0xdc) = uVar3;
    in_x8[0x17] = (undefined8)(uVar7);
    in_x8[0x16] = (undefined8)(uVar6);
    in_x8[0x19] = (undefined8)(uVar9);
    in_x8[0x18] = (undefined8)(uVar8);
    in_x8[0x1b] = (undefined8)(uVar5);
    in_x8[0x1a] = (undefined8)(uVar4);
  }
  return self;
}

static lift_fn_register lift_reg_CampDataBaseManager_getCharaInfo_362160(0x362160UL, (void *)static_cast<CampDataBaseManager * (*)(CampDataBaseManager *, int)>(&CampDataBaseManager_getCharaInfo));
