#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeIiN7cocos2d13EventKeyboard7KeyCodeEEENS_22__unordered_map_hasherIiS5_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiS5_NS_8equal_toIiEELb1EEENS_9allocatorIS5_EEE25__emplace_unique_key_argsIiJRKNS_4pairIKiS4_EEEEENSI_INS_15__hash_iteratorIPNS_11__hash_nodeIS5_PvEEEEbEERKT_DpOT0_ @ 0x5f83f0
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x6f83f0(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static uint64_t asm_5f83f0(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x1000];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[24]); memcpy((void *)((sp + (-64)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((sp + (-64)) + 8), &t, 8); }
  sp = sp + (-64);
  { uint64_t t = (uint64_t)(x[22]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (48))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (48))) + 8), &t, 8); }
  x[29] = sp + (48);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (8))), 8); x[22] = (uint64_t)t; }
  { int32_t t = 0; memcpy(&t, (const void *)(x[1]), 4); x[23] = (uint64_t)(int64_t)t; }
  x[19] = x[0];
  x[21] = x[2];
  if (x[22] == 0) goto L_5f8448;
  v[0] = (u128)(uint64_t)(x[22]);
  v[0] = (u128)lift_cnt8((uint64_t)v[0]);
  v[0] = (u128)lift_sum8((uint64_t)v[0]);
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5f844c;
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[24] = x[23];
  if ((fc && !fz)) goto L_5f8454;
  x[9] = (x[22]) ? (x[23] / x[22]) : 0;
  x[24] = x[23] - x[9] * x[22];
  goto L_5f8454;
L_5f8448:;
  goto L_5f84bc;
L_5f844c:;
  x[9] = x[22] + (-1);
  x[24] = x[9] & x[23];
L_5f8454:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[24] << 3))), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_5f84bc;
  x[9] = x[22] + (-1);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[20] = (uint64_t)t; }
  if (x[20] != 0) goto L_5f8490;
  goto L_5f84bc;
L_5f8470:;
  x[10] = x[10] & x[9];
L_5f8474:;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_5f84bc;
L_5f847c:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[20] + (16))), 4); x[10] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[10]), b = (uint32_t)((uint32_t)x[23]), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5f8554;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[20] = (uint64_t)t; }
  if (x[20] == 0) goto L_5f84bc;
L_5f8490:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[20] + (8))), 8); x[10] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5f847c;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5f8470;
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5f8474;
  x[11] = (x[22]) ? (x[10] / x[22]) : 0;
  x[10] = x[10] - x[11] * x[22];
  { uint64_t a = (uint64_t)(x[10]), b = (uint64_t)(x[24]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_5f847c;
L_5f84bc:;
  x[0] = (uint32_t)(0x18ULL);
  x[0] = (uint64_t)lift_new(x[0]);
  { uint64_t t = 0; memcpy(&t, (const void *)(x[21]), 8); x[8] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(0ULL); memcpy((void *)((x[0]) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[23]); memcpy((void *)((x[0]) + 8), &t, 8); }
  x[20] = x[0];
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[0] + (16))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); v[0] = (u128)t; }
  x[8] = x[8] + (1);
  v[1] = lift_fbits((float)(x[8]));
  if (x[22] == 0) goto L_5f84f8;
  v[2] = lift_fbits((float)(x[22]));
  v[2] = lift_fbits((lift_f32(v[0]) * lift_f32(v[2])));
  { double a = lift_f32(v[2]), b = lift_f32(v[1]); if (a != a || b != b) { fn = 0; fz = 0; fc = 1; fv = 1; } else { fn = a < b; fz = a == b; fc = a >= b; fv = 0; } }
  if (!fn) goto L_5f8564;
L_5f84f8:;
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[8] = x[22] + (-1);
  x[9] = (uint32_t)((!fc) ? 1ULL : 0ULL);
  { uint64_t r = (uint64_t)(x[22]) & (uint64_t)(x[8]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  x[8] = (uint32_t)((!fz) ? 1ULL : 0ULL);
  v[0] = lift_fbits((lift_f32(v[1]) / lift_f32(v[0])));
  x[8] = (uint32_t)((uint32_t)x[9] | (uint32_t)x[8]);
  x[8] = (x[8] & ~0xfffffffffffffffeULL) | ((x[22] << 1) & 0xfffffffffffffffeULL);
  x[9] = (uint64_t)(uint64_t)__builtin_ceil(lift_f32(v[0]));
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[9]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (!fc) ? (uint64_t)x[9] : (uint64_t)(x[8]);
  x[0] = x[19];
  x[0] = (uint64_t)lift_fcall(0x5f85f4UL, x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeIiN7cocos2d13EventKeyboard7KeyCodeEEENS_22__unordered_map_hasherIiS5_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiS5_NS_8equal_toIiEELb1EEENS_9allocatorIS5_EEE6rehashEm
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[22] = (uint64_t)t; }
  x[8] = x[22] + (-1);
  { uint64_t r = (uint64_t)(x[22]) & (uint64_t)(x[8]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_5f854c;
  { uint64_t a = (uint64_t)(x[22]), b = (uint64_t)(x[23]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5f855c;
  x[24] = x[23];
  goto L_5f8564;
L_5f854c:;
  x[24] = x[8] & x[23];
  goto L_5f8564;
L_5f8554:;
  x[1] = 0ULL;
  goto L_5f85dc;
L_5f855c:;
  x[8] = (x[22]) ? (x[23] / x[22]) : 0;
  x[24] = x[23] - x[8] * x[22];
L_5f8564:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[9] + (x[24] << 3))), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5f857c;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8]), 8); x[9] = (uint64_t)t; }
  { uint64_t t = (uint64_t)(x[9]); memcpy((void *)(x[20]), &t, 8); }
  goto L_5f85c8;
L_5f857c:;
  x[8] = x[19];
  { uint64_t t = 0; memcpy(&t, (const void *)(x[8] + (16)), 8); x[10] = (uint64_t)t; }
  x[8] = x[8] + (16);
  { uint64_t t = (uint64_t)(x[10]); memcpy((void *)(x[20]), &t, 8); }
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[8]), &t, 8); }
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[9] + (x[24] << 3))), &t, 8); }
  { uint64_t t = 0; memcpy(&t, (const void *)(x[20]), 8); x[8] = (uint64_t)t; }
  if (x[8] == 0) goto L_5f85cc;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (8))), 8); x[8] = (uint64_t)t; }
  x[9] = x[22] + (-1);
  { uint64_t r = (uint64_t)(x[22]) & (uint64_t)(x[9]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_5f85bc;
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(x[22]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5f85c0;
  x[9] = (x[22]) ? (x[8] / x[22]) : 0;
  x[8] = x[8] - x[9] * x[22];
  goto L_5f85c0;
L_5f85bc:;
  x[8] = x[8] & x[9];
L_5f85c0:;
  { uint64_t t = 0; memcpy(&t, (const void *)(x[19]), 8); x[9] = (uint64_t)t; }
  x[8] = x[9] + (x[8] << 3);
L_5f85c8:;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(x[8]), &t, 8); }
L_5f85cc:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[8] = x[8] + (1);
  { uint64_t t = (uint64_t)(x[8]); memcpy((void *)((x[19] + (24))), &t, 8); }
L_5f85dc:;
  x[0] = x[20];
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (48))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[22] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[21] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[24] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[23] = (uint64_t)t; }
  sp = sp + (64);
  return x[0];
  return x[0];
}

static lift_fn_register lift_reg_asm_5f83f0(0x5f83f0UL, (void *)&asm_5f83f0);
