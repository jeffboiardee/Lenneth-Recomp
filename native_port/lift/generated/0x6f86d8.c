#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeIiN7cocos2d13EventKeyboard7KeyCodeEEENS_22__unordered_map_hasherIiS5_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiS5_NS_8equal_toIiEELb1EEENS_9allocatorIS5_EEE8__rehashEm @ 0x5f86d8
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x6f86d8(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static uint64_t asm_5f86d8(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x1000];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  x[19] = x[0];
  if (x[1] == 0) goto L_5f876c;
  x[20] = x[1];
  x[8] = x[1] >> 61;
  if (x[8] != 0) goto L_5f8854;
  x[0] = x[20] << 3;
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[0]); memcpy((void *)(x[19]), &t, 8); }
  if (x[8] == 0) goto L_5f8714;
  x[0] = x[8];
  lift_delete((void *)x[0]);
L_5f8714:;
  x[8] = 0ULL;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((x[19] + (8))), &t, 8); }
L_5f871c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[9] + (x[8] << 3))), &t, 8); }
  x[8] = x[8] + (1);
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[8]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5f871c;
  x[11] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[11] + (16)), 8); x[8] = (uint64_t)t; }
  x[11] = x[11] + (16);
  if (x[8] == 0) goto L_5f8848;
  v[0] = (u128)(uint64_t)(x[20]);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[9] = (uint64_t)t; }
  v[0] = (u128)lift_cnt8((uint64_t)v[0]);
  v[0] = (u128)lift_sum8((uint64_t)v[0]);
  x[10] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5f8784;
  { uint64_t a = (uint64_t)(x[9]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5f878c;
  x[12] = (x[20]) ? (x[9] / x[20]) : 0;
  x[9] = x[9] - x[12] * x[20];
  goto L_5f878c;
L_5f876c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[0] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)(x[19]), &t, 8); }
  if (x[0] == 0) goto L_5f877c;
  lift_delete((void *)x[0]);
L_5f877c:;
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[19] + (8))), &t, 8); }
  goto L_5f8848;
L_5f8784:;
  x[12] = x[20] + (-1);
  x[9] = x[9] & x[12];
L_5f878c:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[12] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[11]); memcpy((void *)((x[12] + (x[9] << 3))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  if (x[12] == 0) goto L_5f8848;
  x[11] = x[20] + (-1);
  goto L_5f87b0;
L_5f87a4:;
  x[8] = x[12];
L_5f87a8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[12] = (uint64_t)t; }
  if (x[12] == 0) goto L_5f8848;
L_5f87b0:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[12] + (8))), 8); x[13] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5f87d8;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[20]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5f87dc;
  x[14] = (x[20]) ? (x[13] / x[20]) : 0;
  x[13] = x[13] - x[14] * x[20];
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5f87a4;
  goto L_5f87e4;
L_5f87d8:;
  x[13] = x[13] & x[11];
L_5f87dc:;
  { uint64_t a = (uint64_t)(x[13]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5f87a4;
L_5f87e4:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[14] = (uint64_t)t; }
  x[15] = x[12];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 3))), 8); x[16] = (uint64_t)t; }
  if (x[16] == 0) goto L_5f8838;
L_5f87f4:;
  x[14] = x[15];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[15] = (uint64_t)t; }
  if (x[15] == 0) goto L_5f8810;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[12] + (16))), 4); x[16] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[15] + (16))), 4); x[17] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[16]), b = (uint32_t)((uint32_t)x[17]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5f87f4;
L_5f8810:;
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[15] = (uint64_t)t; }
  x[13] = x[13] << 3;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[15] + (x[13] << 0))), 8); x[15] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[15]), 8); x[15] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[15]); memcpy((void *)(x[14]), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[14] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[14] + (x[13] << 0))), 8); x[13] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[12]); memcpy((void *)(x[13]), &t, 8); }
  goto L_5f87a8;
L_5f8838:;
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[14] + (x[13] << 3))), &t, 8); }
  x[8] = x[12];
  x[9] = x[13];
  goto L_5f87a8;
L_5f8848:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  return x[0];
L_5f8854:;
  abort();
  return x[0];
}

static lift_fn_register lift_reg_asm_5f86d8(0x5f86d8UL, (void *)&asm_5f86d8);
