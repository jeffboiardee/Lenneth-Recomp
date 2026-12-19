#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
extern "C" bool etc1_pkm_is_valid(void *param_1);
extern "C" undefined2 etc1_pkm_get_width(void *param_1);
extern "C" undefined2 etc1_pkm_get_height(void *param_1);
long etc1_decode_image(...);
// initWithETCData @ 0x82f3e0

/* cocos2d_Image_initWithETCData(unsigned char const*, long) */

undefined8 __thiscall cocos2d_Image_initWithETCData(Image *self,uchar *param_1,long param_2)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  undefined8 uVar5;
  Configuration *this_00;
  ulong uVar6;
  void *pvVar7;
  size_t sVar8;
  
  uVar5 = (decltype(uVar5))etc1_pkm_is_valid(param_1);
  if ((int)uVar5 != 0) {
    uVar3 = (decltype(uVar3))etc1_pkm_get_width(param_1);
    *(undefined4 *)(((unsigned char *)self) + 0x20) = uVar3;
    iVar4 = etc1_pkm_get_height(param_1);
    uVar5 = 0;
    *(int *)(((unsigned char *)self) + 0x24) = iVar4;
    if ((iVar4 != 0) && (*(int *)(((unsigned char *)self) + 0x20) != 0)) {
      this_00 = (Configuration *)cocos2d_Configuration_getInstance();
      uVar6 = (decltype(uVar6))cocos2d_Configuration_supportsETC(this_00);
      if ((uVar6 & 1) == 0) {
        iVar4 = *(int *)(((unsigned char *)self) + 0x20);
        iVar1 = *(int *)(((unsigned char *)self) + 0x24);
        *(undefined4 *)(((unsigned char *)self) + 0x30) = 3;
        iVar2 = iVar4 * 3;
        sVar8 = (size_t)(iVar2 * iVar1);
        *(size_t *)(((unsigned char *)self) + 0x18) = sVar8;
        pvVar7 = malloc(sVar8);
        *(void **)(((unsigned char *)self) + 0x10) = pvVar7;
        iVar4 = etc1_decode_image(param_1 + 0x10,pvVar7,iVar4,iVar1,3,iVar2);
        if (iVar4 != 0) {
          *(undefined8 *)(((unsigned char *)self) + 0x18) = 0;
          if (*(void **)(((unsigned char *)self) + 0x10) == (void *)0x0) {
            return 0;
          }
          free(*(void **)(((unsigned char *)self) + 0x10));
          return 0;
        }
      }
      else {
        sVar8 = param_2 - 0x10;
        *(undefined4 *)(((unsigned char *)self) + 0x30) = 0xe;
        *(size_t *)(((unsigned char *)self) + 0x18) = sVar8;
        pvVar7 = malloc(sVar8);
        *(void **)(((unsigned char *)self) + 0x10) = pvVar7;
        memcpy(pvVar7,param_1 + 0x10,sVar8);
      }
      uVar5 = 1;
    }
  }
  return uVar5;
}


static lift_fn_register lift_reg_cocos2d_Image_initWithETCData(0x72f3e0UL, (void *)static_cast<undefined8 (*)(Image *, uchar *, long)>(&cocos2d_Image_initWithETCData));
