#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// _ZNSt6__ndk16__treeINS_12__value_typeIN7cocos2d9Texture2D11PixelFormatEKNS3_15PixelFormatInfoEEENS_19__map_value_compareIS4_S7_NS_4lessIS4_EELb1EEENS_9allocatorIS7_EEE7destroyEPNS_11__tree_nodeIS7_PvEE @ 0x785cc4
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x885cc4(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static uint64_t asm_785cc4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x1000];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  if (x[1] == 0) goto L_785d00;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  x[19] = x[1];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[1]), 8); x[1] = (uint64_t)t; }
  x[20] = x[0];
  x[0] = (uint64_t)lift_fcall(0x785cc4UL, x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZNSt6__ndk16__treeINS_12__value_typeIN7cocos2d9Texture2D11PixelFormatEKNS3_15PixelFormatInfoEEENS_19__map_value_compareIS4_S7_NS_4lessIS4_EELb1EEENS_9allocatorIS7_EEE7destroyEPNS_11__tree_nodeIS7_PvEE
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[1] = (uint64_t)t; }
  x[0] = x[20];
  x[0] = (uint64_t)lift_fcall(0x785cc4UL, x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZNSt6__ndk16__treeINS_12__value_typeIN7cocos2d9Texture2D11PixelFormatEKNS3_15PixelFormatInfoEEENS_19__map_value_compareIS4_S7_NS_4lessIS4_EELb1EEENS_9allocatorIS7_EEE7destroyEPNS_11__tree_nodeIS7_PvEE
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  x[0] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  lift_delete((void *)x[0]);
  return x[0];
L_785d00:;
  return x[0];
  return x[0];
}

static lift_fn_register lift_reg_asm_785cc4(0x785cc4UL, (void *)&asm_785cc4);
