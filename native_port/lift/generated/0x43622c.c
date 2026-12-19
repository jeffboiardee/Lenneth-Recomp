#include "native_port/lift/ghidra_shim.h"
#include "native_port/lift/engine_stubs.h"
#include <cstdlib>
#include <cstring>
extern "C" void lift_delete(void *);
// _ZN8CMenuDLC14updateItemListEv @ 0x33622c
// Translated instruction by instruction from the disassembly by matching/loop/asm2c.py --fn.
typedef unsigned __int128 u128;
static uint64_t lift_tls[8];
static inline float lift_f32__0x43622c(u128 v) { uint32_t b = (uint32_t)v; float f; memcpy(&f, &b, 4); return f; }
static inline double lift_f64(u128 v) { uint64_t b = (uint64_t)v; double f; memcpy(&f, &b, 8); return f; }
static inline u128 lift_fbits(float f) { uint32_t b; memcpy(&b, &f, 4); return (u128)b; }
static inline u128 lift_dbits(double d) { uint64_t b; memcpy(&b, &d, 8); return (u128)b; }
static inline uint64_t lift_cnt8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r |= (uint64_t)__builtin_popcountll((v >> (8 * i)) & 0xff) << (8 * i); return r; }
static inline uint64_t lift_sum8(uint64_t v) { uint64_t r = 0; for (int i = 0; i < 8; ++i) r += (v >> (8 * i)) & 0xff; return r; }

static uint64_t asm_33622c(uint64_t a0, uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint64_t a7,
                   double d0, double d1, double d2, double d3, double d4, double d5, double d6, double d7) {
  uint64_t x[31] = {a0, a1, a2, a3, a4, a5, a6, a7};
  u128 v[32] = {lift_dbits(d0), lift_dbits(d1), lift_dbits(d2), lift_dbits(d3), lift_dbits(d4), lift_dbits(d5), lift_dbits(d6), lift_dbits(d7)};
  alignas(16) unsigned char stack[0x4000];
  uint64_t sp = (uint64_t)(stack + sizeof stack); int fn = 0, fz = 0, fc = 0, fv = 0;
  (void)x; (void)v; (void)sp; (void)fn; (void)fz; (void)fc; (void)fv;
  { uint64_t t = (uint64_t)(x[20]); memcpy((void *)((sp + (-32)) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[19]); memcpy((void *)((sp + (-32)) + 8), &t, 8); }
  sp = sp + (-32);
  { uint64_t t = (uint64_t)(x[29]); memcpy((void *)(((sp + (16))) + 0), &t, 8); }
  { uint64_t t = (uint64_t)(x[30]); memcpy((void *)(((sp + (16))) + 8), &t, 8); }
  x[29] = sp + (16);
  x[19] = x[0];
  { uint64_t t = 0; memcpy(&t, (const void *)((x[0] + (184))), 8); x[0] = (uint64_t)t; }
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3b4a88UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN12ScrollModule14forceScrollTopEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[0] = (uint64_t)t; }
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3b4718UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN12ScrollModule15resetButtonListEv
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[0] = (uint64_t)t; }
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3b472cUL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN12ScrollModule14resetScrollValEv
  { u128 t = 0; memcpy(&t, (const void *)((uint64_t)&LIFT_DATA_AT(0x8dde20UL)), 16); v[0] = (u128)t; }
  x[8] = x[19] + (444);
  x[9] = (uint32_t)(0x4ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[9]); memcpy((void *)((x[8] + (16))), &t, 4); }
  { u128 t = (u128)(v[0]); memcpy((void *)(x[8]), &t, 16); }
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (264))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3362a4;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (192))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_336294;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (444))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)(0x28ULL);
  x[8] = x[19] + x[8] * x[9];
  x[1] = x[8] + (240);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x336050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN9CDLCBoard14AdjustItemInfoEP10StItemInfoPv
L_336294:;
  x[20] = (uint32_t)(0x1ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] != 0) goto L_3362b0;
  goto L_3362d8;
L_3362a4:;
  x[20] = (uint32_t)(0ULL);
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (304))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_3362d8;
L_3362b0:;
  x[8] = x[19] + ((uint64_t)(uint32_t)(uint32_t)x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_3362d4;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (448))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)(0x28ULL);
  x[8] = x[19] + x[8] * x[9];
  x[1] = x[8] + (240);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x336050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN9CDLCBoard14AdjustItemInfoEP10StItemInfoPv
L_3362d4:;
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
L_3362d8:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (344))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_336308;
  x[8] = x[19] + ((uint64_t)(uint32_t)(uint32_t)x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_336304;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (452))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)(0x28ULL);
  x[8] = x[19] + x[8] * x[9];
  x[1] = x[8] + (240);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x336050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN9CDLCBoard14AdjustItemInfoEP10StItemInfoPv
L_336304:;
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
L_336308:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (384))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_336338;
  x[8] = x[19] + ((uint64_t)(uint32_t)(uint32_t)x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_336334;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (456))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)(0x28ULL);
  x[8] = x[19] + x[8] * x[9];
  x[1] = x[8] + (240);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x336050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN9CDLCBoard14AdjustItemInfoEP10StItemInfoPv
L_336334:;
  x[20] = (uint32_t)((uint32_t)x[20] + (1));
L_336338:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (424))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_336364;
  x[8] = x[19] + ((uint64_t)(uint32_t)(uint32_t)x[20] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (192))), 8); x[0] = (uint64_t)t; }
  if (x[0] == 0) goto L_336364;
  { int32_t t = 0; memcpy(&t, (const void *)((x[19] + (460))), 4); x[8] = (uint64_t)(int64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[2] = (uint64_t)t; }
  x[9] = (uint32_t)(0x28ULL);
  x[8] = x[19] + x[8] * x[9];
  x[1] = x[8] + (240);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x336050UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN9CDLCBoard14AdjustItemInfoEP10StItemInfoPv
L_336364:;
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (236))), 4); x[8] = (uint64_t)t; }
  if ((uint32_t)x[8] == 0) goto L_336388;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (128))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x2e7560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN8CSprSSBP10StInfoSSAE10SetKeyLockEbb
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (236))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x1ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (fz) goto L_3363ac;
L_336388:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (136))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x2e7560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN8CSprSSBP10StInfoSSAE10SetKeyLockEbb
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (236))), 4); x[8] = (uint64_t)t; }
  { uint32_t a = (uint32_t)((uint32_t)x[8]), b = (uint32_t)(0x2ULL), r = a - b; fn = (int32_t)r < 0; fz = r == 0; fc = a >= b; fv = (int32_t)((a ^ b) & (a ^ r)) < 0; }
  if (!fz) goto L_3363ac;
  x[8] = (uint32_t)(0x5ULL);
  goto L_3363c8;
L_3363ac:;
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (144))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0ULL);
  x[2] = (uint32_t)(0ULL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x2e7560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN8CSprSSBP10StInfoSSAE10SetKeyLockEbb
  { uint32_t t = 0; memcpy(&t, (const void *)((x[19] + (236))), 4); x[8] = (uint64_t)t; }
  x[8] = (uint32_t)((uint32_t)x[8] + (3));
  x[8] = (uint64_t)(int64_t)(int32_t)(uint32_t)x[8];
L_3363c8:;
  x[8] = x[19] + (x[8] << 3);
  { uint64_t t = 0; memcpy(&t, (const void *)((x[8] + (104))), 8); x[0] = (uint64_t)t; }
  x[1] = (uint32_t)(0x1ULL);
  x[2] = (uint32_t)(0ULL);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x2e7560UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN8CSprSSBP10StInfoSSAE10SetKeyLockEbb
  x[8] = (uint32_t)(0x5ULL);
  { uint32_t t = (uint32_t)((uint32_t)x[8]); memcpy((void *)((x[19] + (440))), &t, 4); }
  { uint64_t t = 0; memcpy(&t, (const void *)((x[19] + (184))), 8); x[0] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 0), 8); x[29] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)(((sp + (16))) + 8), 8); x[30] = (uint64_t)t; }
  x[1] = (uint32_t)(0x10ULL);
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 0), 8); x[20] = (uint64_t)t; }
  { uint64_t t = 0; memcpy(&t, (const void *)((sp) + 8), 8); x[19] = (uint64_t)t; }
  sp = sp + (32);
  x[0] = (uint64_t)lift_call_args<long>((unsigned long)(0x3b4358UL), x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);  // _ZN12ScrollModule15addScrollMaxValEi
  return x[0];
  return x[0];
}

static lift_fn_register lift_reg_asm_33622c(0x33622cUL, (void *)&asm_33622c);
