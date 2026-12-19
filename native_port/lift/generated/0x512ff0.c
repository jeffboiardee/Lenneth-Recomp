#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// FadeMain @ 0x512ff0

/* Camp_FadeMain(ACTIONDATA*) */

void Camp_FadeMain(ACTIONDATA *param_1)

{
  ACTIONDATA *pAVar1;
  undefined *puVar2;
  bool bVar3;
  long lVar4;
  unsigned char AVar5;
  uint uVar6;
  
  LiteDraw_begin((LiteDraw *)lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8));
  puVar2 = (decltype(puVar2))lift_load(&PTR_AllFlag1_00bc2158, 0, 8);
  pAVar1 = (ACTIONDATA *)(((unsigned char *)param_1) + 0x10);
  switch(((unsigned char *)param_1)[0x26]) {
  case (unsigned char)0x0:
    uVar6 = *(uint *)pAVar1 - (uint)*(ushort *)(((unsigned char *)param_1) + 0x24);
    *(uint *)pAVar1 = uVar6;
    if ((int)uVar6 < 0) {
LAB_00513154:
      *(undefined8 *)param_1 = 0;
      LiteDraw_reset((LiteDraw *)lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8));
      goto switchD_00513038_caseD_4;
    }
LAB_005130a8:
    uVar6 = uVar6 >> 8 & 0xff;
    goto LAB_005131e8;
  case (unsigned char)0x1:
    uVar6 = *(uint *)((unsigned char *)pAVar1) + (uint)*(ushort *)(((unsigned char *)param_1) + 0x24);
    *(uint *)pAVar1 = uVar6;
    if ((int)uVar6 < 0x10000) goto LAB_005130a8;
    AVar5 = ((unsigned char *)param_1)[0x27];
    goto LAB_00513120;
  case (unsigned char)0x2:
    uVar6 = *(uint *)pAVar1 - (uint)*(ushort *)(((unsigned char *)param_1) + 0x24);
    *(uint *)pAVar1 = uVar6;
    if ((int)uVar6 < 0) goto LAB_00513154;
    bVar3 = false;
LAB_0051321c:
    LiteDraw_drawFadeSlant((LiteDraw *)lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8),0,(float)(uVar6 >> 8 & 0xff) / 255.0,bVar3);
    lVar4 = *(long *)param_1;
    break;
  case (unsigned char)0x3:
    uVar6 = *(uint *)((unsigned char *)pAVar1) + (uint)*(ushort *)(((unsigned char *)param_1) + 0x24);
    *(uint *)pAVar1 = uVar6;
    if ((int)uVar6 < 0x10000) {
      bVar3 = true;
      goto LAB_0051321c;
    }
    *(uint *)pAVar1 = 0x10000;
    AVar5 = (unsigned char)((byte)((unsigned char *)param_1)[0x27] | 1);
    ((unsigned char *)param_1)[0x27] = AVar5;
    ((unsigned char *)param_1)[0x26] = (unsigned char)0x1;
LAB_00513120:
    *(uint *)pAVar1 = 0x10000;
LAB_0051312c:
    ((unsigned char *)param_1)[0x27] = (unsigned char)((byte)AVar5 | 1);
    uVar6 = 0xff;
LAB_005131bc:
    LiteDraw_drawFill((LiteDraw *)lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8),uVar6);
    *(uint *)puVar2 = *(uint *)puVar2 | 0x8000;
    lVar4 = *(long *)param_1;
    break;
  case (unsigned char)0x4:
  case (unsigned char)0x5:
  case (unsigned char)0x6:
  case (unsigned char)0x7:
switchD_00513038_caseD_4:
    lVar4 = *(long *)param_1;
    break;
  case (unsigned char)0x8:
    uVar6 = *(uint *)pAVar1 - (uint)*(ushort *)(((unsigned char *)param_1) + 0x24);
    *(uint *)pAVar1 = uVar6;
    if ((int)uVar6 < 0) goto LAB_00513154;
LAB_005131d8:
    uVar6 = uVar6 >> 8 | 0xffffff00;
LAB_005131e8:
    LiteDraw_drawFill((LiteDraw *)lift_load(&PTR_g_liteDrawFade_00bc0548, 0, 8),uVar6);
    if (*(long *)param_1 != 0) {
      return;
    }
    goto LAB_0051316c;
  case (unsigned char)0x9:
    uVar6 = *(uint *)((unsigned char *)pAVar1) + (uint)*(ushort *)(((unsigned char *)param_1) + 0x24);
    *(uint *)pAVar1 = uVar6;
    if ((int)uVar6 < 0x10001) goto LAB_005131d8;
    *(uint *)pAVar1 = 0x10000;
    ((unsigned char *)param_1)[0x27] = (unsigned char)((byte)((unsigned char *)param_1)[0x27] | 1);
    uVar6 = 0xffffffff;
    goto LAB_005131bc;
  default:
    if (((unsigned char *)param_1)[0x26] != (unsigned char)0x96) goto switchD_00513038_caseD_4;
    uVar6 = *(uint *)pAVar1;
    *(uint *)pAVar1 = uVar6 + *(ushort *)(((unsigned char *)param_1) + 0x24);
    if ((int)(uVar6 + *(ushort *)(((unsigned char *)param_1) + 0x24)) < 0x10000) {
      uVar6 = 0xff;
      goto LAB_005131e8;
    }
    AVar5 = ((unsigned char *)param_1)[0x27];
    *(uint *)pAVar1 = 0x10000;
    goto LAB_0051312c;
  }
  if (lVar4 == 0) {
LAB_0051316c:
    *(uint *)puVar2 = *(uint *)puVar2 & 0xfffffffb;
  }
  return;
}


static lift_fn_register lift_reg_Camp_FadeMain(0x412ff0UL, (void *)static_cast<void (*)(ACTIONDATA *)>(&Camp_FadeMain));
