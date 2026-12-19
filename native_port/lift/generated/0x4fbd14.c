#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getCh_sub_getCtrl @ 0x4fbd14

/* MessageAccess_getCh_sub_getCtrl(unsigned int, unsigned char const*&) */

uint __thiscall MessageAccess_getCh_sub_getCtrl(MessageAccess *self,uint param_1,uchar **param_2)

{
  ushort uVar1;
  uchar *puVar2;
  
  if (param_1 == 10) {
    return 0xff004000;
  }
  if (param_1 != 0xb) {
    if (param_1 == 0xc) {
      return 0xff004001;
    }
    return param_1;
  }
  puVar2 = (uchar *)(*param_2);
  uVar1 = (decltype(uVar1))CONCAT11(*puVar2,puVar2[1]);
  if (uVar1 < 0x6364) {
    if (uVar1 < 0x5272) {
      if (uVar1 < 0x4664) {
        if (uVar1 == 0x4266) {
LAB_004fbfc0:
          *param_2 = puVar2 + 2;
          return 0xff00400b;
        }
        if (uVar1 == 0x426f) {
          *param_2 = puVar2 + 2;
          return 0xff00400a;
        }
        if (uVar1 == 0x4272) {
          *param_2 = puVar2 + 2;
          return 0xff004009;
        }
      }
      else {
        switch(uVar1) {
        case 0x4664:
          *param_2 = puVar2 + 2;
          return 0xff004015;
        case 0x4665:
        case 0x4667:
        case 0x4668:
        case 0x4669:
        case 0x466a:
        case 0x466b:
        case 0x466c:
        case 0x466d:
        case 0x466e:
        case 0x4670:
        case 0x4671:
        case 0x4673:
        case 0x4674:
        case 0x4675:
        case 0x4676:
          break;
        case 0x4666:
switchD_004fbda0_caseD_4666:
          *param_2 = puVar2 + 2;
          return 0xff00400e;
        case 0x466f:
switchD_004fbda0_caseD_466f:
          *param_2 = puVar2 + 2;
          return 0xff00400d;
        case 0x4672:
          goto switchD_004fbda0_caseD_4672;
        case 0x4677:
switchD_004fbda0_caseD_4677:
          *param_2 = puVar2 + 2;
          return 0xff00400f;
        default:
          if (uVar1 == 0x4e70) {
            *param_2 = puVar2 + 2;
            return 0xff004010;
          }
        }
      }
    }
    else if (uVar1 < 0x566f) {
      if (uVar1 == 0x5272) {
switchD_004fbee4_caseD_5772:
        *param_2 = puVar2 + 2;
        return 0xff004013;
      }
      if (uVar1 == 0x5365) {
        *param_2 = puVar2 + 2;
        return 0xff004014;
      }
      if (uVar1 == 0x536d) {
LAB_004fbe38:
        *param_2 = puVar2 + 2;
        return 0xff004011;
      }
    }
    else {
      switch(uVar1) {
      case 0x5766:
switchD_004fbee4_caseD_5766:
        *param_2 = puVar2 + 2;
        return 0xff004006;
      case 0x5767:
      case 0x5768:
      case 0x5769:
      case 0x576a:
      case 0x576b:
      case 0x576c:
      case 0x576e:
      case 0x5770:
      case 0x5771:
        break;
      case 0x576d:
switchD_004fbee4_caseD_576d:
        *param_2 = puVar2 + 2;
        return 0xff004012;
      case 0x576f:
switchD_004fbee4_caseD_576f:
        *param_2 = puVar2 + 2;
        return 0xff004005;
      case 0x5772:
        goto switchD_004fbee4_caseD_5772;
      default:
        if (uVar1 == 0x566f) {
LAB_004fc038:
          *param_2 = puVar2 + 2;
          return 0xff004008;
        }
        if (uVar1 == 0x5672) {
LAB_004fc028:
          *param_2 = puVar2 + 2;
          return 0xff004007;
        }
      }
    }
  }
  else if (uVar1 < 0x6b77) {
    if (uVar1 < 0x6565) {
      switch(uVar1) {
      case 0x6364:
        goto switchD_004fbee4_caseD_5772;
      case 0x636c:
      case 0x6372:
        goto switchD_004fbee4_caseD_5766;
      case 0x636f:
        *param_2 = puVar2 + 2;
        return 0xff004004;
      case 0x6374:
        goto switchD_004fbee4_caseD_576f;
      }
    }
    else {
      if (uVar1 == 0x6565) goto LAB_004fbfc0;
      if (uVar1 == 0x6573) goto switchD_004fbda0_caseD_4677;
      if (uVar1 == 0x6865) goto LAB_004fc038;
    }
  }
  else if (uVar1 < 0x766c) {
    if (uVar1 < 0x7267) {
      if (uVar1 == 0x6b77) {
        *param_2 = puVar2 + 2;
        return 0xff004002;
      }
      if (uVar1 == 0x706e) goto switchD_004fbda0_caseD_466f;
    }
    else {
      if (uVar1 == 0x7267) goto switchD_004fbda0_caseD_4666;
      if (uVar1 == 0x7370) {
        *param_2 = puVar2 + 2;
        return 0xff004003;
      }
    }
  }
  else if (uVar1 < 0x7672) {
    if (uVar1 == 0x766c) goto switchD_004fbda0_caseD_4672;
    if (uVar1 == 0x766f) goto switchD_004fbee4_caseD_576d;
  }
  else {
    if (uVar1 == 0x7672) {
switchD_004fbda0_caseD_4672:
      *param_2 = puVar2 + 2;
      return 0xff00400c;
    }
    if (uVar1 == 0x7769) goto LAB_004fc028;
    if (uVar1 == 0x7774) goto LAB_004fbe38;
  }
  if (*puVar2 == '@') {
    *param_2 = puVar2 + 1;
    return 0xff004016;
  }
  return 0xb;
}


static lift_fn_register lift_reg_MessageAccess_getCh_sub_getCtrl(0x3fbd14UL, (void *)static_cast<uint (*)(MessageAccess *, uint, uchar **)>(&MessageAccess_getCh_sub_getCtrl));
