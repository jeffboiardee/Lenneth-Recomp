#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeIiN7cocos2d13EventKeyboard7KeyCodeEEENS_22__unordered_map_hasherIiS5_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiS5_NS_8equal_toIiEELb1EEENS_9allocatorIS5_EEE6rehashEm @ 0x5f85f4
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x6f85f4(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static uint64_t asm_5f85f4(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x1000];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[21]); memcpy((void *)(sp + (-48)), &t, 8); }
  sp = sp + (-48);
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (32))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (32))) + 8), &t, 8); }
  x[29] = sp + (32);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; x[8] = (uint64_t)r; }
  x[19] = x[0];
  if (!fz) goto L_5f8618;
  x[20] = (uint32_t)(0x2ULL);
  goto L_5f8630;
L_5f8618:;
  x[20] = x[1];
  { uint64_t r = (uint64_t)(x[1]) & (uint64_t)(x[8]); fn = (int64_t)r < 0; fz = r == 0; fc = 0; fv = 0; }
  if (fz) goto L_5f8630;
  x[0] = x[20];
  { uint64_t n = x[0]; if (n < 2) n = 2; for (;; ++n) { bool pr = true; for (uint64_t d = 2; d * d <= n; ++d) if (n % d == 0) { pr = false; break; } if (pr) break; } x[0] = n; }  // std::__next_prime
  x[20] = x[0];
L_5f8630:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (8))), 8); x[21] = (uint64_t)t; }
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((!fc || fz)) goto L_5f8648;
  x[0] = x[19];
  x[1] = x[20];
  goto L_5f86b8;
L_5f8648:;
  if (fc) goto L_5f86c8;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (24))), 8); x[8] = (uint64_t)t; }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (32))), 4); v[0] = (u128)t; }
  { uint64_t a = (uint64_t)(x[21]), b = (uint64_t)(0x3ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  v[1] = lift_fbits((float)(x[8]));
  v[0] = lift_fbits((lift_f32(v[1]) / lift_f32(v[0])));
  x[0] = (uint64_t)(uint64_t)__builtin_ceil(lift_f32(v[0]));
  if (!fc) goto L_5f86a0;
  v[0] = (u128)(uint64_t)(x[21]);
  v[0] = (u128)lift_cnt8((uint64_t)v[0]);
  v[0] = (u128)lift_sum8((uint64_t)v[0]);
  x[8] = (uint32_t)((uint64_t)(v[0] & 0xffffffffULL));
  { uint64_t a = (uint64_t)(x[8]), b = (uint64_t)(0x1ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if ((fc && !fz)) goto L_5f86a0;
  { uint64_t a = (uint64_t)(x[0]), b = (uint64_t)(0x2ULL), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fc) goto L_5f86a4;
  x[8] = x[0] + (-1);
  x[8] = (x[8]) ? (uint64_t)__builtin_clzll(x[8]) : 64ULL;
  x[8] = (uint32_t)(-(uint32_t)x[8]);
  x[9] = (uint32_t)(0x1ULL);
  x[0] = x[9] << (x[8] & 63);
  goto L_5f86a4;
L_5f86a0:;
  { uint64_t n = x[0]; if (n < 2) n = 2; for (;; ++n) { bool pr = true; for (uint64_t d = 2; d * d <= n; ++d) if (n % d == 0) { pr = false; break; } if (pr) break; } x[0] = n; }  // std::__next_prime
L_5f86a4:;
  { uint64_t a = (uint64_t)(x[20]), b = (uint64_t)(x[0]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  x[1] = (!fc) ? (uint64_t)x[0] : (uint64_t)(x[20]);
  { uint64_t a = (uint64_t)(x[1]), b = (uint64_t)(x[21]), r = a - b; fn = (int64_t)r < 0; fz = r == 0; fc = a >= b; fv = (int64_t)((a ^ b) & (a ^ r)) < 0; }
  if (fc) goto L_5f86c8;
  x[0] = x[19];
L_5f86b8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  x[0] = (uint64_t)lift_fcall(0x5f86d8UL, x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZNSt6__ndk112__hash_tableINS_17__hash_value_typeIiN7cocos2d13EventKeyboard7KeyCodeEEENS_22__unordered_map_hasherIiS5_NS_4hashIiEELb1EEENS_21__unordered_map_equalIiS5_NS_8equal_toIiEELb1EEENS_9allocatorIS5_EEE8__rehashEm
  return x[0];
L_5f86c8:;
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (32))) + 8), 8); x[30] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[19] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(sp), 8); x[21] = (uint64_t)t; }
  sp = sp + (48);
  return x[0];
  return x[0];
}

static lift_fn_register lift_reg_asm_5f85f4(0x5f85f4UL, (void *)&asm_5f85f4);
