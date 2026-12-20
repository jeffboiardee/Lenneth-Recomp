#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include "native_port/lift/image_lib_stubs.h"
// getChWidthF @ 0x4fc1fc

/* MessageAccess_getChWidthF(unsigned int, float, float, float, unsigned int, float*) */

float __thiscall
MessageAccess_getChWidthF(MessageAccess *self,uint param_1,float param_2,float param_3,float param_4,uint param_5,
          float *param_6)

{
  // Hand-fixed from the disassembly (ELF 0x3fc1fc): Ghidra dropped addWidthPreEx's float result and rebuilt the
  // return value from float values instead of bits, so every glyph width was garbage (message text never drawn).
  if (param_4 == 255.0f) {
    param_4 = (float)((unsigned char *)self)[0x25];
  }
  if (param_3 == -128.0f) {
    param_3 = *(float *)(((unsigned char *)self) + 0x20);
  }
  float pre = 0.0f;
  float width = 0.0f;
  if ((param_1 >> 0x18) < 0xff) {
    long info = (long)FontCharResource_getChFontTableInfo(0);
    if (info != 0) {
      ChFontTable *table = (ChFontTable *)FontCharResource_searchChFontTable(param_1, 0);
      ushort base = *(ushort *)(info + 0x10);
      if (base == 0) {
        base = *(ushort *)(info + 0xc);
      }
      if (table == (ChFontTable *)0x0) {
        width = (float)base;
      } else {
        width = (float)*(ushort *)(((unsigned char *)table) + 0xc);
        pre = FontCharResource_ChFontTable_addWidthPreEx(table, param_5, (float)base, true);
      }
    }
  }
  float w = (param_4 * (pre + width * param_2 + 2.5f)) / 41.0f;
  if (param_6 != (float *)0x0) {
    *param_6 = (param_4 * pre) / 41.0f;
  }
  if (param_1 == 0x20) {
    w = w * 0.36f;
  }
  return param_3 + w;
}


static lift_fn_register lift_reg_MessageAccess_getChWidthF(0x3fc1fcUL, (void *)static_cast<float (*)(MessageAccess *, uint, float, float, float, uint, float *)>(&MessageAccess_getChWidthF));
